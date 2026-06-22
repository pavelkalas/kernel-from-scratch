#!/bin/bash

SILENT=0
for arg in "$@"; do
    if [ "$arg" = "--silent" ]; then
        SILENT=1
    fi
done

if [ $SILENT -eq 0 ]; then
    echo "Instaluji potřebné balíčky..."
fi

sudo apt update > /dev/null 2>&1
sudo apt install -y build-essential nasm grub-pc-bin xorriso qemu-system-x86 > /dev/null 2>&1

if [ $SILENT -eq 0 ]; then
    echo "Instalace dokončena"
fi
