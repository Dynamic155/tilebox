#!/bin/sh
# Builds BloodBox.app and BloodBox.dmg from a finished program: package.sh PROGRAM OUT_DIR
set -eu
program=$1
out=$2
here=$(cd "$(dirname "$0")" && pwd)
app="$out/BloodBox.app"

rm -rf "$app" "$out/BloodBox.dmg"
mkdir -p "$app/Contents/MacOS" "$app/Contents/Resources"
cp "$program" "$app/Contents/MacOS/BloodBox"
chmod 755 "$app/Contents/MacOS/BloodBox"
cp "$here/Info.plist" "$app/Contents/Info.plist"
plutil -lint "$app/Contents/Info.plist"

work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
mkdir "$work/BloodBox.iconset"
for size in 16 32 128 256 512; do
  sips -z $size $size "$here/icon.png" --out "$work/BloodBox.iconset/icon_${size}x${size}.png" >/dev/null
  twice=$((size * 2))
  sips -z $twice $twice "$here/icon.png" --out "$work/BloodBox.iconset/icon_${size}x${size}@2x.png" >/dev/null
done
iconutil -c icns "$work/BloodBox.iconset" -o "$app/Contents/Resources/BloodBox.icns"

# An ad-hoc signature: Apple Silicon refuses to start a program without one.
codesign --force --sign - "$app"
codesign --verify --deep --strict "$app"

mkdir "$work/disk"
cp -R "$app" "$work/disk/"
ln -s /Applications "$work/disk/Applications"
hdiutil create -volname BloodBox -srcfolder "$work/disk" -ov -format UDZO "$out/BloodBox.dmg"
