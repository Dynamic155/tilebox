#!/bin/sh
# Builds TileBox.app and TileBox.dmg from a finished program: package.sh PROGRAM OUT_DIR
set -eu
program=$1
out=$2
here=$(cd "$(dirname "$0")" && pwd)
app="$out/TileBox.app"

rm -rf "$app" "$out/TileBox.dmg"
mkdir -p "$app/Contents/MacOS" "$app/Contents/Resources"
cp "$program" "$app/Contents/MacOS/TileBox"
chmod 755 "$app/Contents/MacOS/TileBox"
cp "$here/Info.plist" "$app/Contents/Info.plist"
plutil -lint "$app/Contents/Info.plist"

work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
mkdir "$work/TileBox.iconset"
for size in 16 32 128 256 512; do
  sips -z $size $size "$here/icon.png" --out "$work/TileBox.iconset/icon_${size}x${size}.png" >/dev/null
  twice=$((size * 2))
  sips -z $twice $twice "$here/icon.png" --out "$work/TileBox.iconset/icon_${size}x${size}@2x.png" >/dev/null
done
iconutil -c icns "$work/TileBox.iconset" -o "$app/Contents/Resources/TileBox.icns"

# An ad-hoc signature: Apple Silicon refuses to start a program without one.
codesign --force --sign - "$app"
codesign --verify --deep --strict "$app"

mkdir "$work/disk"
cp -R "$app" "$work/disk/"
ln -s /Applications "$work/disk/Applications"
hdiutil create -volname TileBox -srcfolder "$work/disk" -ov -format UDZO "$out/TileBox.dmg"
