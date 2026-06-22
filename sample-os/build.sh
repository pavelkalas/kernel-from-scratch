#!/bin/bash

SILENT=0
for arg in "$@"; do
    if [ "$arg" = "--silent" ]; then
        SILENT=1
    fi
done

if [ $SILENT -eq 0 ]; then
    echo "Probíhá build OS..."
fi

set -e

rm -rf *.o *.bin *.iso

nasm -f elf32 boot.asm -o boot.o
gcc -m32 -ffreestanding -c kernel.c -o kernel.o
gcc -m32 -ffreestanding -c flox_helper.c -o flox_helper.o
ld -m elf_i386 -T linker.ld -o kernel.bin boot.o kernel.o flox_helper.o

mkdir -p iso/boot/grub
cp kernel.bin iso/boot/

cat > iso/boot/grub/grub.cfg << 'GRUB_CFG'
set timeout=0
set default=0

menuentry "MyOS" {
    multiboot /boot/kernel.bin
    boot
}
GRUB_CFG

grub-mkrescue -o os.iso iso > /dev/null 2>&1

if [ $SILENT -eq 0 ]; then
    echo "Build dokončen - os.iso vytvořen"
fi
