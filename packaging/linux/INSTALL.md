# BloodBox on Linux

The Linux release is a portable x86-64 archive built on Ubuntu 24.04.
It requires a 64-bit Linux desktop, a Vulkan-capable graphics driver
(or Mesa software Vulkan), and the Wayland/X11 and font libraries.

On Ubuntu 24.04 or a compatible distribution, install the runtime
components if they are not present:

```sh
sudo apt install libwayland-client0 libxcb1 libxcb-randr0 libxkbcommon0 libfreetype6 libharfbuzz0b libfontconfig1 libdbus-1-3 libvulkan1 mesa-vulkan-drivers fonts-dejavu-core
```

Extract the archive and launch the wrapper (keep the included `lib` directory):

```sh
tar -xzf BloodBox-linux-x64.tar.gz
cd BloodBox
./bloodbox --demo
```

Run `./bloodbox` without `--demo` to connect to a router. Do not run BloodBox
as root. The release bundles the upstream wgpu-native v29.0.1.1 shared
library with its license notices. The rest of the desktop libraries are
supplied by your distribution. Other distributions may require equivalent
packages and a compatible glibc.

BloodBox is experimental. RouterOS API traffic is unencrypted.
Use an isolated management network or an encrypted VPN.
