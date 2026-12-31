#!/usr/bin/env python3
"""Local OpenSSL TLS shim regression checks. No external servers or real credentials."""
import ctypes as C
import pathlib
import ssl
import subprocess
import tempfile

ROOT = pathlib.Path(__file__).resolve().parents[1]

def run(*args):
    subprocess.run(args, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

def main():
    with tempfile.TemporaryDirectory() as tmp:
        d = pathlib.Path(tmp)
        run("cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-shared", "-fPIC",
            str(ROOT/"native/tls.c"), "-ldl", "-o", str(d/"tls.so"))
        lib = C.CDLL(str(d/"tls.so"))
        lib.bb_tls_new.argtypes = [C.c_char_p, C.c_size_t, C.c_char_p, C.c_size_t, C.c_uint32]
        lib.bb_tls_new.restype = C.c_uint64
        lib.bb_tls_free.argtypes = [C.c_uint64]
        lib.bb_tls_free.restype = None
        lib.bb_tls_step.argtypes = [C.c_uint64]
        lib.bb_tls_step.restype = C.c_int32
        for name in ("feed", "take", "read", "write"):
            fn = getattr(lib, "bb_tls_"+name)
            fn.argtypes = [C.c_uint64, C.c_void_p, C.c_size_t]
            fn.restype = C.c_int32
        for name in ("ca", "wrong"):
            run("openssl", "req", "-x509", "-newkey", "rsa:2048", "-nodes", "-days", "2",
                "-subj", "/CN="+name, "-addext", "basicConstraints=critical,CA:TRUE",
                "-keyout", str(d/(name+".key")), "-out", str(d/(name+".pem")))
        run("openssl", "req", "-new", "-newkey", "rsa:2048", "-nodes", "-subj", "/CN=router.test",
            "-keyout", str(d/"leaf.key"), "-out", str(d/"leaf.csr"))
        (d/"extensions").write_text("basicConstraints=critical,CA:FALSE\nsubjectAltName=DNS:router.test,IP:127.0.0.1\nextendedKeyUsage=serverAuth\n")
        run("openssl", "x509", "-req", "-in", str(d/"leaf.csr"), "-CA", str(d/"ca.pem"),
            "-CAkey", str(d/"ca.key"), "-CAcreateserial", "-days", "1",
            "-extfile", str(d/"extensions"), "-out", str(d/"leaf.pem"))
        ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
        ctx.minimum_version = ssl.TLSVersion.TLSv1_2
        ctx.load_cert_chain(d/"leaf.pem", d/"leaf.key")
        def scenario(name, ca, ip, expected):
            host = name.encode()
            path = str(d/ca).encode()
            h = lib.bb_tls_new(host, len(host), path, len(path), ip)
            assert h, "TLS setup (OpenSSL 3 required)"
            out = C.create_string_buffer(65536)
            rx, tx = ssl.MemoryBIO(), ssl.MemoryBIO()
            server = ctx.wrap_bio(rx, tx, server_side=True)
            def client_to_server():
                while True:
                    n = lib.bb_tls_take(h, out, len(out))
                    assert n >= 0
                    if n == 0: break
                    rx.write(out.raw[:n])
            def server_to_client():
                while tx.pending:
                    chunk = tx.read(min(tx.pending, 65536))
                    assert lib.bb_tls_feed(h, chunk, len(chunk)) == len(chunk)
            try:
                marker = b"no-login-before-verify"
                assert lib.bb_tls_write(h, marker, len(marker)) < 0
                assert lib.bb_tls_read(h, out, len(out)) < 0
                established = False
                for _ in range(50):
                    state = lib.bb_tls_step(h)
                    client_to_server()
                    if state < 0:
                        break
                    try:
                        server.do_handshake()
                    except (ssl.SSLWantReadError, ssl.SSLWantWriteError):
                        pass
                    except ssl.SSLError:
                        server_to_client()
                        break
                    server_to_client()
                    if state == 1:
                        established = True
                        break
                assert established == expected, (name, ca, established)
                if established:
                    message = b"router-login-example"
                    assert lib.bb_tls_write(h, message, len(message)) == len(message)
                    client_to_server()
                    assert server.read(1024) == message
                    reply = b"router-answer"
                    server.write(reply)
                    server_to_client()
                    n = lib.bb_tls_read(h, out, len(out))
                    assert out.raw[:n] == reply
                else:
                    assert lib.bb_tls_write(h, marker, len(marker)) < 0
                print(f"PASS {name}, {ca}: {'verified' if established else 'rejected'}")
            finally:
                lib.bb_tls_free(h)
        scenario("router.test", "ca.pem", 0, True)
        scenario("127.0.0.1", "ca.pem", 1, True)
        scenario("imposter.test", "ca.pem", 0, False)
        scenario("127.0.0.2", "ca.pem", 1, False)
        scenario("router.test", "wrong.pem", 0, False)
        ctx.maximum_version = ssl.TLSVersion.TLSv1_2
        scenario("router.test", "ca.pem", 0, True)
        missing = str(d/"missing.pem").encode()
        assert lib.bb_tls_new(b"router.test", len(b"router.test"), missing, len(missing), 0) == 0
        print("PASS invalid CA path rejected")
        print("All TLS shim tests passed.")

if __name__ == "__main__":
    main()
