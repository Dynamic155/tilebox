# BloodBox

Formerly TileBox. See [the 0.2.0 changes](CHANGELOG.md).

A desktop manager for MikroTik RouterOS devices with tiling panes, written in [Blood](https://github.com/anomalyco/blood).

![Overview, interfaces and log side by side (earlier TileBox design)](docs/home.png)

BloodBox talks to the official RouterOS API. It needs RouterOS 6.43 or newer with the `api` service on.

> **Early version.** It has only been tested against the simulated router in this repository, not against real hardware. Try it on a spare device or a CHR before using it on a network that matters.
>
> **The connection is not encrypted.** The API on port 8728 sends the password and everything else in the clear. Use it on a trusted network or through a VPN. The encrypted API (port 8729) is not supported and is rejected. Nonstandard ports do not make the connection encrypted.

## What it does

- **Finds routers for you.** Devices on your network appear on the sign-in screen, using the same discovery as WinBox. Click one and type the password.
- **Every menu.** The common screens are hand-made: overview, interfaces with live traffic, addresses, routes, DHCP, firewall, NAT, address lists and log. **All menus** opens the rest. On RouterOS 7, BloodBox asks the router what it can do and builds the tables and forms from the answer. RouterOS 6 gets a built-in list of common menus.
- **Every command.** Ping, traceroute, torch, backup, reboot and the others get a form, and live output with a Stop button. You can also type commands.
- **Editing:** add, edit, enable, disable, reorder and remove entries. Only the fields you change are sent. Removing always asks first, and Undo and Redo use the router's own history, which may include changes made by other clients.
- **Tiling:** drag a pane by its title to an edge to dock it, or to the middle to swap. Drag the gaps to resize. Four workspaces keep separate layouts per router, restored across restart. Use the command palette to reset them.
- **Ctrl K** opens or runs anything by name.
- **Connection status:** last reply age, pending requests, stale read warnings and an explicit unencrypted-transport indicator.
- **Themes:** eight to choose from in Settings, dark and light, including a high contrast one.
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

Download the latest experimental build from [GitHub Releases](../../releases). Unreleased CI builds are available from the [Build workflow](../../actions/workflows/build.yml). Choose **Try the demo** to look around without a router.

- **Windows:** download and extract `BloodBox-windows-x64.zip` and run `bloodbox.exe`. The program is not signed, so Windows may ask before running it.
- **macOS 15 or newer, Apple Silicon or Intel:** download and open `BloodBox-macos-universal.dmg` and drag BloodBox to Applications. The app is not notarized by Apple, so the first start is blocked. Open **System Settings > Privacy & Security**, scroll down and choose **Open Anyway**. Allow local network access when asked, or no routers will be found.

- **Linux x86-64 (Ubuntu 24.04 baseline):** download `BloodBox-linux-x64.tar.gz`, extract it, and run `./bloodbox --demo` from the extracted folder. See [Linux installation](packaging/linux/INSTALL.md) for runtime dependencies. The package includes wgpu-native.

Each release also includes `SHA256SUMS.txt` to verify the three downloads.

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

Commit the changes to the repository, then create a version tag matching `package.blood` (for this version, `v0.2.0`) and push it. Alternatively, include `[publish-release]` in the release commit message when pushing to `main`; the workflow creates the version tag. The **Build and release** workflow compiles, tests and smoke-tests all three platforms, then creates a GitHub prerelease with checksums. It does not publish if any build fails. Windows and macOS builds are not signed by a trusted publisher; the macOS bundle is ad-hoc signed only.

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
