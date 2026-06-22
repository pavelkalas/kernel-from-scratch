#!/bin/bash

SILENT=0
for arg in "$@"; do
    if [ "$arg" = "--silent" ]; then
        SILENT=1
    fi
done

if [ $SILENT -eq 0 ]; then
    echo "Mažu přechodné soubory..."
fi

rm -rf *.o *.bin *.iso iso

if [ $SILENT -eq 0 ]; then
    echo "Vyčištěno"
fi
