#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TARGET_FILE="$ROOT/aarch64.json"
KERNEL_PATH="$ROOT/target/aarch64/release/infinityos-kernel"
ISO_DIR="$ROOT/build/aarch64/iso_root"
ISO_FILE="$ROOT/build/aarch64/InfinityOS.iso"

CARGO_BIN="${CARGO_BIN:-$(command -v cargo 2>/dev/null || echo "$HOME/.cargo/bin/cargo") }"

# trim trailing spaces if cargo was not found in PATH but exists at the default rustup location
CARGO_BIN="${CARGO_BIN%%[[:space:]]}"

if [ ! -x "$CARGO_BIN" ]; then
  echo "cargo not found. Install rustup and make sure cargo is in PATH."
  exit 1
fi

echo "Building kernel..."
"$CARGO_BIN" build --release --target "$TARGET_FILE"

mkdir -p "$ISO_DIR"
cp "$KERNEL_PATH" "$ISO_DIR/InfinityOS.elf"
cp "$ROOT/limine.conf" "$ISO_DIR/limine.conf"

for asset in \
  /usr/share/limine/limine-uefi-cd.bin
 do
  cp "$asset" "$ISO_DIR/"
done

mkdir -p "$ROOT/build"
xorriso -as mkisofs \
  -e limine-uefi-cd.bin \
  -no-emul-boot \
  -efi-boot-part --efi-boot-image \
  --protective-msdos-label \
  "$ISO_DIR" \
  -o "$ISO_FILE" \

echo "ISO created: $ISO_FILE"

qemu-system-aarch64 -bios /usr/share/ovmf/aarch64/QEMU_EFI.fd -cdrom build/aarch64/InfinityOS.iso -serial stdio -M virt -cpu cortex-a72 -m 1G -device ramfb -device qemu-xhci -device usb-kbd