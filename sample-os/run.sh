#!/bin/bash

SILENT=0
for arg in "$@"; do
    if [ "$arg" = "--silent" ]; then
        SILENT=1
    fi
done

if [ $SILENT -eq 0 ]; then
    echo "Spouštím OS v QEMU..."
fi

qemu-system-i386 -cdrom os.iso -vga std
