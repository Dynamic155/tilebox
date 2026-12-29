# TileBox

A desktop manager for MikroTik RouterOS devices with tiling panes, written in [Blood](https://github.com/anomalyco/blood).

![Overview, interfaces and log side by side](docs/home.png)

TileBox talks to the official RouterOS API. It needs RouterOS 6.43 or newer with the `api` service on.

> **Early version.** It has only been tested against the simulated router in this repository, not against real hardware. Try it on a spare device or a CHR before using it on a network that matters.
>
> **The connection is not encrypted.** The API on port 8728 sends the password and everything else in the clear. Use it on a trusted network or through a VPN. The encrypted API (port 8729) is not supported yet.

## What it does

- **Screens:** overview, interfaces with live traffic, addresses, routes, DHCP leases and servers, firewall rules, NAT, address lists, log, and a command pane.
- **Editing:** add, edit, enable, disable, reorder and remove entries. Only the fields you change are sent. Removing always asks first.
- **Tiling:** drag a pane by its title to an edge to dock it, or to the middle to swap. Drag the gaps to resize. Four workspaces keep separate layouts.
- **Ctrl K** opens or runs anything by name.
- **Recent routers** are remembered. Passwords never are.

![Six panes](docs/many.png)
![Firewall](docs/firewall.png)

## Get it

Open the latest run of the [Build workflow](../../actions/workflows/build.yml), download `tilebox-windows` and run `tilebox.exe`. Choose **Try the demo** to look around without a router. The program is not signed, so Windows may ask before running it.

## Keys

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

Double-click an entry to edit it.

## Build

You need Blood 0.0.26 and what its [UI library](https://github.com/anomalyco/blood/tree/v0.0.26/pkg/ui) lists for your system.

```sh
blood test
blood build tilebox.main -o tilebox
./tilebox --demo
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

TileBox is not affiliated with MikroTik. MikroTik, RouterOS and WinBox are trademarks of their owner.
