/* BloodBox verified TLS over memory BIOs. Native OpenSSL 3, loaded on demand.
 * No custom cryptography, trust bypass, anonymous ciphers, or protocol fallback.
 * One GUI thread owns all TLS handles. The application owns the TCP sockets. */
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
typedef HMODULE Library;
static Library ssl_lib(void) { return LoadLibraryExW(L"libssl-3-x64.dll", NULL, LOAD_LIBRARY_SEARCH_APPLICATION_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32); }
static Library crypto_lib(void) { return LoadLibraryExW(L"libcrypto-3-x64.dll", NULL, LOAD_LIBRARY_SEARCH_APPLICATION_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32); }
#define SYM(lib, name) GetProcAddress(lib, name)
#else
#include <dlfcn.h>
typedef void *Library;
#ifdef __APPLE__
static Library ssl_lib(void) {
    Library lib = dlopen("/opt/homebrew/opt/openssl@3/lib/libssl.3.dylib", RTLD_NOW|RTLD_LOCAL);
    return lib ? lib : dlopen("/usr/local/opt/openssl@3/lib/libssl.3.dylib", RTLD_NOW|RTLD_LOCAL);
}
static Library crypto_lib(void) {
    Library lib = dlopen("/opt/homebrew/opt/openssl@3/lib/libcrypto.3.dylib", RTLD_NOW|RTLD_LOCAL);
    return lib ? lib : dlopen("/usr/local/opt/openssl@3/lib/libcrypto.3.dylib", RTLD_NOW|RTLD_LOCAL);
}
#else
static Library ssl_lib(void) { return dlopen("libssl.so.3", RTLD_NOW|RTLD_LOCAL); }
static Library crypto_lib(void) { return dlopen("libcrypto.so.3", RTLD_NOW|RTLD_LOCAL); }
#endif
#define SYM(lib, name) dlsym(lib, name)
#endif

/* OpenSSL 3 public C ABI types, opaque as documented. The executable has no
 * linked OpenSSL dependency; missing/incompatible libraries fail TLS closed. */
typedef struct ssl_ctx_st SSL_CTX;
typedef struct ssl_st SSL;
typedef struct ssl_method_st SSL_METHOD;
typedef struct bio_st BIO;
typedef struct bio_method_st BIO_METHOD;
typedef struct x509_st X509;
typedef struct x509_store_ctx_st X509_STORE_CTX;
typedef struct X509_VERIFY_PARAM_st X509_VERIFY_PARAM;
typedef int (*VerifyCallback)(int, X509_STORE_CTX *);
static struct {
    Library ssl, crypto;
    const SSL_METHOD *(*method)(void);
    SSL_CTX *(*ctx_new)(const SSL_METHOD *);
    void (*ctx_free)(SSL_CTX *);
    long (*ctx_ctrl)(SSL_CTX *, int, long, void *);
    uint64_t (*ctx_options)(SSL_CTX *, uint64_t);
    void (*verify)(SSL_CTX *, int, VerifyCallback);
    int (*trust)(SSL_CTX *, const char *, const char *);
    SSL *(*ssl_new)(SSL_CTX *);
    void (*ssl_free)(SSL *);
    long (*ssl_ctrl)(SSL *, int, long, void *);
    int (*host)(SSL *, const char *);
    void (*hostflags)(SSL *, unsigned);
    X509_VERIFY_PARAM *(*param)(SSL *);
    int (*ip)(X509_VERIFY_PARAM *, const char *);
    void (*set_bio)(SSL *, BIO *, BIO *);
    void (*connect_state)(SSL *);
    int (*handshake)(SSL *);
    int (*error)(const SSL *, int);
    long (*verify_result)(const SSL *);
    X509 *(*peer)(const SSL *);
    void (*x509_free)(X509 *);
    int (*ssl_read)(SSL *, void *, int);
    int (*ssl_write)(SSL *, const void *, int);
    const BIO_METHOD *(*mem)(void);
    BIO *(*bio_new)(const BIO_METHOD *);
    int (*bio_free)(BIO *);
    int (*bio_read)(BIO *, void *, int);
    int (*bio_write)(BIO *, const void *, int);
    size_t (*pending)(BIO *);
    void (*err_clear)(void);
    unsigned int (*version_major)(void);
} api;

#define LOAD(member, library, name) do {     /* POSIX dlsym and Windows GetProcAddress both return callable addresses. */     void (*p)(void) = (void (*)(void))SYM(api.library, name);     if (!p || sizeof(api.member) != sizeof(p)) return 0;     memcpy(&api.member, &p, sizeof(p)); } while (0)

static int loaded(void) {
    static int ready = 0, attempted = 0;
    if (attempted) return ready;
    attempted = 1;
    api.crypto = crypto_lib();
    api.ssl = ssl_lib();
    if (!api.crypto || !api.ssl) return 0;
    LOAD(version_major, crypto, "OPENSSL_version_major");
    if (api.version_major() != 3) return 0;
    LOAD(method, ssl, "TLS_client_method");
    LOAD(ctx_new, ssl, "SSL_CTX_new");
    LOAD(ctx_free, ssl, "SSL_CTX_free");
    LOAD(ctx_ctrl, ssl, "SSL_CTX_ctrl");
    LOAD(ctx_options, ssl, "SSL_CTX_set_options");
    LOAD(verify, ssl, "SSL_CTX_set_verify");
    LOAD(trust, ssl, "SSL_CTX_load_verify_locations");
    LOAD(ssl_new, ssl, "SSL_new");
    LOAD(ssl_free, ssl, "SSL_free");
    LOAD(ssl_ctrl, ssl, "SSL_ctrl");
    LOAD(host, ssl, "SSL_set1_host");
    LOAD(hostflags, ssl, "SSL_set_hostflags");
    LOAD(param, ssl, "SSL_get0_param");
    LOAD(ip, crypto, "X509_VERIFY_PARAM_set1_ip_asc");
    LOAD(set_bio, ssl, "SSL_set_bio");
    LOAD(connect_state, ssl, "SSL_set_connect_state");
    LOAD(handshake, ssl, "SSL_do_handshake");
    LOAD(error, ssl, "SSL_get_error");
    LOAD(verify_result, ssl, "SSL_get_verify_result");
    LOAD(peer, ssl, "SSL_get1_peer_certificate");
    LOAD(x509_free, crypto, "X509_free");
    LOAD(ssl_read, ssl, "SSL_read");
    LOAD(ssl_write, ssl, "SSL_write");
    LOAD(mem, crypto, "BIO_s_mem");
    LOAD(bio_new, crypto, "BIO_new");
    LOAD(bio_free, crypto, "BIO_free");
    LOAD(bio_read, crypto, "BIO_read");
    LOAD(bio_write, crypto, "BIO_write");
    LOAD(pending, crypto, "BIO_ctrl_pending");
    LOAD(err_clear, crypto, "ERR_clear_error");
    ready = 1;
    return 1;
}

typedef struct {
    SSL_CTX *ctx;
    SSL *ssl;
    BIO *rx, *tx;
    int verified;
} Tls;

static Tls *get(uint64_t h) { return (Tls *)(uintptr_t)h; }
static char *string(const uint8_t *p, size_t n, size_t max) {
    if (!p || !n || n > max || memchr(p, 0, n)) return NULL;
    char *s = malloc(n + 1);
    if (s) { memcpy(s, p, n); s[n] = 0; }
    return s;
}

uint64_t bb_tls_new(const uint8_t *host, size_t host_len, const uint8_t *ca, size_t ca_len, uint32_t ip) {
    if (!loaded()) return 0;
    char *name = string(host, host_len, 253);
    char *path = string(ca, ca_len, 4096);
    Tls *t = calloc(1, sizeof(*t));
    if (!t || !name || !path) goto fail;
    api.err_clear();
    t->ctx = api.ctx_new(api.method());
    if (!t->ctx) goto fail;
    /* SSL_CTRL_SET_MIN_PROTO_VERSION=123; TLS1_2_VERSION=0x0303. */
    if (api.ctx_ctrl(t->ctx, 123, 0x0303, NULL) != 1) goto fail;
    api.ctx_options(t->ctx, (UINT64_C(1) << 17) | (UINT64_C(1) << 30)); /* no compression or renegotiation */
    api.verify(t->ctx, 1 /* SSL_VERIFY_PEER */, NULL);
    /* Explicit user-selected CA only: no silent trust-on-first-use. */
    if (api.trust(t->ctx, path, NULL) != 1) goto fail;
    t->ssl = api.ssl_new(t->ctx);
    if (!t->ssl) goto fail;
    /* X509_CHECK_FLAG_NEVER_CHECK_SUBJECT (SAN required), NO_PARTIAL_WILDCARDS. */
    api.hostflags(t->ssl, 0x20u | 0x4u);
    if (ip) {
        if (api.ip(api.param(t->ssl), name) != 1) goto fail;
    } else {
        /* Prevent an IP literal / special reference from accidentally using DNS validation. */
        if (api.host(t->ssl, name) != 1) goto fail;
        /* SSL_CTRL_SET_TLSEXT_HOSTNAME=55; TLSEXT_NAMETYPE_host_name=0. */
        if (api.ssl_ctrl(t->ssl, 55, 0, name) != 1) goto fail;
    }
    /* SSL_CTRL_MODE=33; accept moving write buffers + partial writes. */
    api.ssl_ctrl(t->ssl, 33, 3, NULL);
    t->rx = api.bio_new(api.mem());
    t->tx = api.bio_new(api.mem());
    if (!t->rx || !t->tx) goto fail;
    api.set_bio(t->ssl, t->rx, t->tx);
    api.connect_state(t->ssl);
    free(name); free(path);
    return (uint64_t)(uintptr_t)t;
fail:
    if (t) {
        if (t->rx) api.bio_free(t->rx);
        if (t->tx) api.bio_free(t->tx);
        if (t->ssl) api.ssl_free(t->ssl);
        if (t->ctx) api.ctx_free(t->ctx);
        free(t);
    }
    free(name); free(path);
    return 0;
}

void bb_tls_free(uint64_t h) {
    Tls *t = get(h);
    if (t) { api.ssl_free(t->ssl); api.ctx_free(t->ctx); free(t); }
}

static int32_t result(Tls *t, int n) {
    if (n > 0) return n;
    int e = api.error(t->ssl, n);
    if (e == 2 || e == 3) return 0; /* WANT_READ / WANT_WRITE */
    return e == 6 ? -2 : -1;
}

int32_t bb_tls_step(uint64_t h) {
    Tls *t = get(h);
    if (!t) return -1;
    if (t->verified) return 1;
    api.err_clear();
    int n = api.handshake(t->ssl);
    if (n != 1) return result(t, n);
    X509 *cert = api.peer(t->ssl);
    if (!cert || api.verify_result(t->ssl) != 0) {
        if (cert) api.x509_free(cert);
        return -1;
    }
    api.x509_free(cert);
    t->verified = 1;
    return 1;
}

int32_t bb_tls_feed(uint64_t h, const uint8_t *p, size_t n) {
    Tls *t = get(h);
    if (!t || n > 65536 || api.pending(t->rx) > 1048576 - n) return -1;
    if (!n) return 0;
    return api.bio_write(t->rx, p, (int)n) == (int)n ? (int32_t)n : -1;
}

int32_t bb_tls_take(uint64_t h, uint8_t *p, size_t n) {
    Tls *t = get(h);
    if (!t || n > 65536) return -1;
    if (!api.pending(t->tx)) return 0;
    return api.bio_read(t->tx, p, (int)n);
}

int32_t bb_tls_read(uint64_t h, uint8_t *p, size_t n) {
    Tls *t = get(h);
    if (!t || !t->verified || !n || n > 65536) return -1;
    api.err_clear();
    return result(t, api.ssl_read(t->ssl, p, (int)n));
}

int32_t bb_tls_write(uint64_t h, const uint8_t *p, size_t n) {
    Tls *t = get(h);
    if (!t || !t->verified || !n || n > 16384 || api.pending(t->tx) > 1048576) return -1;
    api.err_clear();
    return result(t, api.ssl_write(t->ssl, p, (int)n));
}
