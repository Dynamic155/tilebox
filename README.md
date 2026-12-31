# BloodBox

Formerly TileBox. See [the 0.5.0 Lab preview](CHANGELOG.md).

A desktop manager for MikroTik RouterOS devices with tiling panes, written in [Blood](https://github.com/anomalyco/blood).

![Overview, interfaces and log side by side (earlier TileBox design)](docs/home.png)

BloodBox talks to the official RouterOS API. It needs RouterOS 6.43 or newer with either the `api-ssl` service configured with a certificate or the explicitly selected legacy `api` service.

> **Early version.** It has only been tested against the simulated router in this repository, not against real hardware. Try it on a spare device or a CHR before using it on a network that matters.
>
> **Verified TLS is the default (8729).** Select a trusted CA PEM and connect using a DNS name or IP address included in the router certificate SAN. Plain API (8728) remains an explicit option for trusted networks/VPNs only; it exposes the password and data. There is no automatic TLS downgrade.

## Verified API-SSL

1. Configure a RouterOS service certificate with a DNS/IP subject alternative name. Trust its issuing CA and export the CA public certificate as a PEM on the computer running BloodBox.
2. Select **Verified TLS** (default 8729), enter the matching device name/IP and the PEM file's path.
3. Install OpenSSL 3 from a trusted maintained distribution. On Linux the loader uses `libssl.so.3` and `libcrypto.so.3`; on macOS it uses the Homebrew openssl@3 installation; on Windows place the matching x64 `libssl-3-x64.dll` and `libcrypto-3-x64.dll` from an authorized OpenSSL 3 installation beside the executable. They are not bundled.
4. Connect. The TLS 1.2+ handshake must verify the chain and the reference identity before the login is sent. Invalid certificates, missing OpenSSL or handshake errors fail closed. No trust-on-first-use or skip-verification option is present.

No revocation/OCSP validation is implemented in this preview. Keep the OpenSSL distribution patched. See [OpenSSL 3 documentation](https://docs.openssl.org/3.0/man3/SSL_set1_host/) and [RouterOS backup documentation](https://help.mikrotik.com/docs/spaces/ROS/pages/40992852/Backup). Actual hardware and platform TLS integration still need testing.

## What it does

- **Finds routers for you.** Devices on your network appear on the sign-in screen, using the same discovery as WinBox. Click one and type the password.
- **Every menu.** The common screens are hand-made: overview, interfaces with live traffic, addresses, routes, DHCP, firewall, NAT, address lists and log. **All menus** opens the rest. On RouterOS 7, BloodBox asks the router what it can do and builds the tables and forms from the answer. RouterOS 6 gets a built-in list of common menus.
- **Every command.** Ping, traceroute, torch, backup, reboot and the others get a form, and live output with a Stop button. You can also type commands.
- **Editing:** add, edit, enable, disable, reorder and remove entries. Only the fields you change are sent. Removing always asks first, and Undo and Redo use the router's own history, which may include changes made by other clients.
- **Tiling:** drag a pane by its title to an edge to dock it, or to the middle to swap. Drag the gaps to resize. Up to eight named workspaces keep separate layouts per router, restored across restart. Create, rename or remove empty workspaces from Workspaces. Use the command palette to reset them.
- **Session tabs:** up to five independent online/demo/sign-in sessions. Ctrl/Cmd+N creates a tab; switching leaves other tabs connected. Disconnect before closing a tab.
- **Topology:** observed interface adjacency from RouterOS neighbor discovery and bridge membership; not a complete multi-hop physical map.
- **Traffic monitor:** follow an interface selected in a table or topology and retain up to 900 samples in memory per session, resetting on disconnect.
- **Config snapshots:** locally retain up to eight redacted snapshots across routers, based on seven known configuration tables. Compare the newest snapshot with earlier ones; rule order changes are included. These are non-atomic, read-only audit copies, not full restore images. Configuration values such as comments and IP addresses may be sensitive.
- **Native backups:** password-protected AES-SHA256 RouterOS backup files via the dedicated verified-TLS form. Files stay on the router, and must be retrieved using a secure file-transfer path.
- **Linked inspector:** open the Inspector pane and select a table row to see its live fields without an overlay.
- **Ctrl K** opens or runs anything by name.
- **Connection status:** last reply age, pending requests, stale read warnings and an explicit verified-TLS or unencrypted-transport indicator.
- **Appearance:** Operations is the redesigned default shell. In Settings → Appearance → Interface, select Classic for the previous shell and pane chrome. Switching preserves router sessions, pane trees, theme, and selections.
- **Themes:** nine to choose from in Settings, including the crimson-and-black BloodBox theme inspired by [blood-lang.org](https://blood-lang.org/), the existing dark/light themes, and a high-contrast option.
- **Recent routers** are remembered. Passwords are never saved to the settings file; recognised secret fields are visually masked.

![Nearby routers on the sign-in screen](docs/signin.png)
![The menu browser with screens built from the router](docs/menus.png)

### What WinBox does that BloodBox does not

- Connect by MAC address. The API needs an IP address.
- Safe Mode. RouterOS does not document it for the API. Newer versions list a `safe-mode` menu, but it has not been tested here.
- Drag files to and from the router.

### If no routers appear

- WinBox and BloodBox cannot both search at once. Close WinBox.
- On Windows, allow BloodBox through the firewall when it asks.
- On a Mac, turn BloodBox on under **System Settings > Privacy & Security > Local Network**.
- Discovery does not cross routers or most VPNs. Type the address instead.

![Themes in Settings](docs/settings.png)
![Six panes](docs/many.png)
![Firewall](docs/firewall.png)

## Get it

Download the latest experimental build from [GitHub Releases](../../releases). Unreleased CI builds are available from the [Build workflow](../../actions/workflows/build.yml). Choose **Router lab** on the login screen to start a simulated router without hardware.

- **Windows:** download and extract `BloodBox-windows-x64.zip` and run `bloodbox.exe`. The program is not signed, so Windows may ask before running it.
- **macOS 15 or newer, Apple Silicon or Intel:** download and open `BloodBox-macos-universal.dmg` and drag BloodBox to Applications. The app is not notarized by Apple, so the first start is blocked. Open **System Settings > Privacy & Security**, scroll down and choose **Open Anyway**. Allow local network access when asked, or no routers will be found.

- **Linux x86-64 (Ubuntu 24.04 baseline):** download `BloodBox-linux-x64.tar.gz`, extract it, and run `./bloodbox --demo` from the extracted folder. See [Linux installation](packaging/linux/INSTALL.md) for runtime dependencies. The package includes wgpu-native.

Each release also includes `SHA256SUMS.txt` to verify the three downloads.

## Router Lab — local testing

From a signed-out session, click **Router lab**. Each of the four built-in fixtures
(Office gateway, Branch office, Clean router, ISP edge) uses the normal RouterOS
API codec and independent in-memory simulator state. Create another router tab
to run more than one fixture alongside real-router sessions. Simulator configuration
edits are in memory and disappear on disconnect. Layouts and configuration snapshots
are scoped by preset (the existing office demo settings are retained). The ISP fixture
is a large synthetic data set, not a packet-level ISP network emulator.

### Genuine RouterOS CHR (experimental)

1. Install a trusted QEMU build with graphical console support on your computer.
2. Click **Open MikroTik CHR downloads**, choose the official **x86-64 RAW disk**
   image, download it in your browser and extract the ZIP. No RouterOS or QEMU
   binaries are redistributed or installed by BloodBox.
3. Enter the absolute paths to the QEMU executable (`qemu-system-x86_64` or
   `qemu-system-x86_64.exe`) and extracted `.img`, then click **Start disposable CHR**.
4. Use QEMU's graphical/serial console to complete RouterOS initial setup. Set a
   strong lab password, ensure the guest has a suitable address (QEMU's usual
   user-net guest address is 10.0.2.15), and configure the API service. Verified
   API-SSL requires a certificate with the localhost IP SAN and a CA PEM on the host.
5. Click **Open local CHR login** to pre-fill 127.0.0.1:18729 and select a trusted CA.
   For testing plain API on this isolated loopback connection only, explicitly
   select Plain API (18728) and enable that service in the guest.
6. Disconnect, reopen Router lab and click **Stop VM · discard changes** (or exit
   BloodBox). The VM is a disposable snapshot; no persistent virtual disk edits
   are retained. Closing the QEMU window or rebooting the guest stops the VM too.

The launcher uses QEMU software x86 emulation (TCG), a temporary snapshot,
512 MiB RAM, two vCPUs and restricted user-mode networking. The only configured
host forwards bind to loopback ports 18728 (API) and 18729 (API-SSL); there is no
bridged networking, host file sharing, or QEMU monitor. Only one managed VM
per BloodBox process is supported. This is not a security sandbox for untrusted
disk images or executables: use official RouterOS images and a trusted QEMU install.
QEMU and the genuine CHR boot/login flow have not yet been exercised in this preview's
test environment. The browser-assisted download requires manual extraction and
path entry; integrated download/extraction, persistent VMs, and multi-VM topology
management are not included yet.

## Keys

On a Mac, use Cmd for Ctrl and Option for Alt.

| Keys | Action |
|---|---|
| Ctrl K | Open or run anything |
| Ctrl T, Ctrl Shift T | Split right, split below |
| Ctrl W | Close pane |
| Alt Z | Zoom pane |
| Alt arrows | Move focus |
| Alt Shift arrows | Swap with the neighbouring pane |
| Ctrl Alt arrows | Resize |
| Ctrl 1 to 4 | Switch workspace |
| Ctrl , | Settings |

Double-click an entry to edit it.

## Make a release

Commit the changes to the repository, then create a version tag matching `package.blood` (for this version, `v0.5.0`) and push it. Alternatively, include `[publish-release]` in the release commit message when pushing to `main`; the workflow creates the version tag. The **Build and release** workflow compiles, tests and smoke-tests all three platforms, then creates a GitHub prerelease with checksums. It does not publish if any build fails. Windows and macOS builds are not signed by a trusted publisher; the macOS bundle is ad-hoc signed only.

## Build

You need Blood 0.0.26 and what its [UI library](https://github.com/anomalyco/blood/tree/v0.0.26/pkg/ui) lists for your system.

```sh
blood check
blood test
blood build tilebox.main -o bloodbox
./bloodbox --demo
```

To try the network code without a router, build and start the simulator, then connect to `127.0.0.1` as `admin` with the password you gave it:

```sh
blood build tilebox.router.main -o router
./router secret
```

| Folder | Contents |
|---|---|
| `ros/` | API protocol, client and simulated router |
| `tile/` | Tiling layout |
| `app/` | Screens, state and drawing |
| `dev/` | Simulator server and screenshot tool |

To add a RouterOS menu, add a `Screen` to `app/screens.blood`.

BloodBox is not affiliated with MikroTik. MikroTik, RouterOS and WinBox are trademarks of their owner.
