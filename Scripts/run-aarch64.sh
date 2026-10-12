#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
KERNEL_PATH=$1
ISO_DIR="$ROOT/build/aarch64/iso_root"
ISO_FILE="$ROOT/build/aarch64/InfinityOS.iso"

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

qemu-system-aarch64 -bios /usr/share/ovmf/aarch64/QEMU_EFI.fd -cdrom build/aarch64/InfinityOS.iso -serial stdio -M virt -cpu cortex-a72 -m 4G -device ramfb -device qemu-xhci -device usb-kbd