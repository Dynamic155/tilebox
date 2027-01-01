# BloodBox

Formerly TileBox. See [what changed in 0.8.0](CHANGELOG.md).

A desktop manager for MikroTik RouterOS devices with tiling panes, written in [Blood](https://github.com/anomalyco/blood).

![Home workspace: overview, interfaces, topology map and recent events](docs/home.png)

The screenshots below are native application renders using simulated routers, not concept mockups.

BloodBox talks to the official RouterOS API. It needs RouterOS 6.43 or newer with either the `api-ssl` service configured with a certificate or the explicitly selected legacy `api` service.

> **Early version.** It has only been tested against the simulated router in this repository, not against real hardware. Try it on a spare device or a CHR before using it on a network that matters.
>
> **Verified TLS is the default (8729).** Select a trusted CA PEM and connect using a DNS name or IP address included in the router certificate SAN. Plain API (8728) remains an explicit option for trusted networks/VPNs only; it exposes the password and data. There is no automatic TLS downgrade.

## Verified API-SSL

1. Configure a RouterOS service certificate with a DNS/IP subject alternative name. Trust its issuing CA and export the CA public certificate as a PEM on the computer running BloodBox.
2. Under **Protocol** select **API-SSL** (default 8729), enter the matching device name/IP and the PEM file's path.
3. Install OpenSSL 3 from a trusted maintained distribution. On Linux the loader uses `libssl.so.3` and `libcrypto.so.3`; on macOS it uses the Homebrew openssl@3 installation; on Windows place the matching x64 `libssl-3-x64.dll` and `libcrypto-3-x64.dll` from an authorized OpenSSL 3 installation beside the executable. They are not bundled.
4. Connect. The TLS 1.2+ handshake must verify the chain and the reference identity before the login is sent. Invalid certificates, missing OpenSSL or handshake errors fail closed. No trust-on-first-use or skip-verification option is present.

No revocation/OCSP validation is implemented in this preview. Keep the OpenSSL distribution patched. See [OpenSSL 3 documentation](https://docs.openssl.org/3.0/man3/SSL_set1_host/) and [RouterOS backup documentation](https://help.mikrotik.com/docs/spaces/ROS/pages/40992852/Backup). Actual hardware and platform TLS integration still need testing.

## What it does

- **Finds routers for you.** The Devices page lists routers on your network, using the same discovery as WinBox, next to the ones you saved. Click one and type the password. **Not seen** means a saved router did not answer the search; it can still be reachable, for example over a VPN.
- **Saved routers, recent ones and groups**, with search and filters. Untick **Remember router** to keep a router out of the saved list.
- **Every menu.** The common screens are hand-made: overview, interfaces with live traffic, addresses, routes, DHCP, firewall, NAT, address lists and log. **All menus** opens the rest. On RouterOS 7, BloodBox asks the router what it can do and builds the tables and forms from the answer. RouterOS 6 gets a built-in list of common menus.
- **Every command.** Ping, traceroute, torch, backup, reboot and the others get a form, and live output with a Stop button. You can also type commands.
- **Editing:** add, edit, enable, disable, reorder and remove entries. Only the fields you change are sent. Removing always asks first, and Undo and Redo use the router's own history, which may include changes made by other clients.
- **Tiling:** drag a pane by its title to an edge to dock it, or to the middle to swap. Drag the gaps to resize. Up to eight named workspaces keep separate layouts per router, restored across restart. Create, rename or remove empty workspaces from Workspaces. Use the command palette to reset them.
- **Session tabs:** up to five independent online/demo/sign-in sessions. Ctrl/Cmd+N creates a tab; switching leaves other tabs connected. Closing a tab disconnects it, unless a change is still waiting for the router.
- **A workspace made for you.** BloodBox notices which screens you use most and, after about 20 minutes of work, suggests a **For you** workspace with them. It learns separately for edge, core, access and user routers, switches and wireless devices, works out the type of each router by itself, and lets you correct it. You see a preview first, and nothing moves until you accept. Your other routers of that type get it when you next connect. Only screen names and how much each is used are kept, on this computer. Turn it off or clear it under **Settings > Your profile**.
- **Topology map:** default routes on the left, neighbours, VLANs and tunnels on the right, coloured by state. Click one to see its traffic. It shows what this router knows, not a complete multi-hop map. Scroll down for every port and its bridge.
- **Traffic monitor:** follow an interface selected in a table or topology and retain up to 900 samples in memory per session, resetting on disconnect.
- **Config snapshots:** locally retain up to eight redacted snapshots across routers, based on seven known configuration tables. Compare the newest snapshot with earlier ones; rule order changes are included. These are non-atomic, read-only audit copies, not full restore images. Configuration values such as comments and IP addresses may be sensitive.
- **Native backups:** password-protected AES-SHA256 RouterOS backup files via the dedicated verified-TLS form. Files stay on the router, and must be retrieved using a secure file-transfer path.
- **Linked inspector:** open the Inspector pane and select a table row to see its live fields without an overlay.
- **Ctrl K** opens or runs anything by name.
- **Connection status:** last reply age, pending requests, stale read warnings and an explicit verified-TLS or unencrypted-transport indicator.
- **Two looks:** Modern is the default. **Settings > Interface > Classic** brings back the original, simpler one. Switching keeps sessions, panes and theme.
- **Themes:** nine to choose from in Settings, including the crimson-and-black BloodBox theme inspired by [blood-lang.org](https://blood-lang.org/), the existing dark/light themes, and a high-contrast option.
- **Recent routers** are remembered. Passwords are never saved to the settings file; recognised secret fields are visually masked.

![Nearby routers on the sign-in screen](docs/signin.png)

### What WinBox does that BloodBox does not

- Connect by MAC address. The API needs an IP address.
- Safe Mode. RouterOS does not document it for the API. Newer versions list a `safe-mode` menu, but it has not been tested here.
- Drag files to and from the router.

### If no routers appear

- WinBox and BloodBox cannot both search at once. Close WinBox.
- On Windows, allow BloodBox through the firewall when it asks.
- On a Mac, turn BloodBox on under **System Settings > Privacy & Security > Local Network**.
- Discovery does not cross routers or most VPNs. Type the address instead.

![A workspace suggested from what you use most](docs/profile.png)
![Themes in Settings](docs/settings.png)
![Operations workspace: topology, traffic monitoring and linked inspector](docs/many.png)
![Firewall rules in the BloodBox theme](docs/firewall.png)
![Optional Classic interface](docs/classic.png)

## Get it

Download the latest experimental build from [GitHub Releases](../../releases). Unreleased CI builds are available from the [Build workflow](../../actions/workflows/build.yml). Choose **Router lab** on the login screen to start a simulated router without hardware.

- **Windows:** download and extract `BloodBox-windows-x64.zip` and run `bloodbox.exe`. The program is not signed, so Windows may ask before running it.
- **macOS 15 or newer, Apple Silicon or Intel:** download and open `BloodBox-macos-universal.dmg` and drag BloodBox to Applications. The app is not notarized by Apple, so the first start is blocked. Open **System Settings > Privacy & Security**, scroll down and choose **Open Anyway**. Allow local network access when asked, or no routers will be found.

- **Linux x86-64 (Ubuntu 24.04 baseline):** download `BloodBox-linux-x64.tar.gz`, extract it, and run `./bloodbox --demo` from the extracted folder. See [Linux installation](packaging/linux/INSTALL.md) for runtime dependencies. The package includes wgpu-native.

Each release also includes `SHA256SUMS.txt` to verify the three downloads.

### macOS opens in the Dock but no window appears

Quit BloodBox completely, then run `/Applications/BloodBox.app/Contents/MacOS/BloodBox --demo --no-discovery` in Terminal. This opens a simulated router without discovering devices. If the window still does not appear, copy the Terminal diagnostics and include your macOS version and processor (Intel or Apple Silicon) in a GitHub issue. No router credentials or configuration exports are needed. The macOS build uses Metal and requires macOS 15 or later.


## Router Lab — local testing

From a signed-out session, click **Router lab**. There are two modes:

### Topology editor

![Saved simulated lab with five nodes, a disabled link and a checkpoint inspector](docs/lab-topology.png)

- Create up to 12 saved nodes (Office gateway, Branch office, Clean router, ISP edge or synthetic switch) and up to 24 links. Rename and drag nodes to arrange the graph.
- Select a router and open its session; use another tab for other nodes. Up to five sessions run simultaneously.
- Simulate a node outage or a down link, and choose Idle, Normal or High generated traffic. Links gate generated traffic rather than forwarding real packets.
- Edit each simulated router using normal RouterOS screens. Fixture configuration changes persist locally, separately from real routers; recognized secret fields are excluded.
- Disconnect the specific node to create, restore or delete up to three configuration checkpoints. Checkpoints store a redacted fixture table state, not live sessions, traffic history buffers or login passwords.
- Export the project to a new absolute JSON file path. Import validates a bounded local file into an empty lab. Exports include network addresses and comments; treat them as sensitive. Layouts and audit snapshots from normal router workspaces are separate from lab exports.

**Presets & CHR** also offers the original four disposable in-memory presets. Those edits disappear on disconnect. No real router or external VM is needed for simulated labs.

### Genuine RouterOS CHR (experimental)

![Router lab presets, CHR version download and persistent disk controls](docs/lab-presets.png)

1. Install a trusted QEMU build with graphical console support. BloodBox searches the system PATH and common install locations, or accepts an absolute executable path.
2. Enter a numeric RouterOS release version (e.g. 7.16.2), then **Download & extract image**. BloodBox uses installed curl with HTTPS certificate validation and a bounded ZIP parser to extract only the expected x86-64 RAW disk. The official download page and manually extracted image path remain available as a fallback. Only explicit user-selected versions are fetched; no image is bundled.
3. Choose **Start disposable CHR** to discard guest disk changes, or **Create persistent copy** followed by **Start persistent CHR** to preserve a separate managed disk. The original raw image is not modified in either mode.
4. In the QEMU console, complete RouterOS setup: set a lab password, ensure the guest has a suitable address (QEMU's usual user-net guest address is 10.0.2.15), and configure API-SSL with a certificate with a localhost IP SAN. Select your CA PEM in BloodBox.
5. Click **Open local CHR login** to pre-fill 127.0.0.1:18729. Plain API (18728) is available only when explicitly selected.
6. For persistent disks, shut down RouterOS normally before exiting BloodBox. With the VM off, save/replace the single offline disk checkpoint or restore it (confirmed overwrite). Force stop or closing BloodBox during a running VM can cause guest filesystem corruption.

The launcher uses software x86 emulation (TCG), 512 MiB RAM, two vCPUs and restricted user-mode networking. Host forwards bind only to loopback ports 18728/18729. Use one BloodBox process at a time with its managed CHR disk. No QEMU monitor, host file sharing, bridged networking, or real multi-VM network orchestration is implemented. Synthetic switches/links are not connected to the CHR VM. QEMU and CHR remain independently installed/licensed; their genuine download, boot, TLS login and disk-checkpoint workflow has not yet been tested end to end in this environment. The current preview should be tested on a lab device before production use.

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

Commit the changes to the repository, then create a version tag matching `package.blood` (for this version, `v0.6.0`) and push it. Alternatively, include `[publish-release]` in the release commit message when pushing to `main`; the workflow creates the version tag. The **Build and release** workflow compiles, tests and smoke-tests all three platforms, then creates a GitHub prerelease with checksums. It does not publish if any build fails. Windows and macOS builds are not signed by a trusted publisher; the macOS bundle is ad-hoc signed only.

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
