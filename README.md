# kernel-from-scratch

Jednoduchej 32bit x86 kernel psanej od nuly v C a x86 assembleru.

Je to spíš experiment / learning projekt než něco hotovýho. Cíl je pochopit, co se děje od bootu až po běžící kernel, bez žádnýho Linuxu pod tím.

Uvnitř zatím najdeš:
- VGA text output (psaní na obrazovku bez OS)
- jednoduchou práci s klávesnicí
- RAM filesystem
- základní prostředí pro další rozšiřování kernelu

---

# Build a spuštění

Testováno na Linuxu.

Na build potřebuješ:

- GCC
- NASM
- LD
- GRUB
- Xorriso
- QEMU

Na Ubuntu/Debianu:

```bash
sudo apt update
sudo apt install build-essential nasm grub-pc-bin xorriso qemu-system-x86
```

nebo jednoduše:

```bash
./install.sh
```

---

## Sestavení systému

Projekt se buildí jedním příkazem:

```bash
./build.sh
```

Co se během toho stane:

1. přeloží se bootloader (`boot.asm`)
2. přeloží se C část (`kernel.c`, `flox_helper.c`)
3. všechno se nalinkuje dohromady
4. vytvoří se bootovací ISO

Výstup:

```text
os.iso
```

---

## Co dělá `build.sh`

V podstatě jen spouští pár příkazů za sebou.

### Bootloader

```bash
nasm -f elf32 boot.asm -o boot.o
```

### Kernel

```bash
gcc -m32 -ffreestanding -c kernel.c -o kernel.o
gcc -m32 -ffreestanding -c flox_helper.c -o flox_helper.o
```

Parametr `-ffreestanding` znamená, že to neběží pod žádným OS a nemá standardní knihovnu.

### Linkování

```bash
ld -m elf_i386 -T linker.ld -o kernel.bin boot.o kernel.o flox_helper.o
```

### ISO

```bash
grub-mkrescue -o os.iso iso
```

---

## Spuštění

```bash
./run.sh
```

Interně:

```bash
qemu-system-i386 -cdrom os.iso -vga std
```

---

## Vyčištění projektu

```bash
./clean.sh
```

Smaže:
- .o soubory
- kernel.bin
- os.iso
- iso/ složku

---

## Jak to funguje

GRUB načte kernel a předá mu řízení.

Od té chvíle běží už jen kernel:
- VGA output
- klávesnice
- RAM filesystem

---

## Multiboot magic (0x1BADB002)

Tohle číslo je taková “heslo” pro GRUB (Multiboot v1).

Když GRUB bootuje kernel, hledá v něm Multiboot hlavičku. A právě hodnota:

```
0x1BADB002
```

říká GRUBu:
> „hej, tohle je kernel kompatibilní s Multiboot specifikací“

Bez toho by GRUB vůbec nevěděl, že to má bootovat jako kernel.

V praxi se to v assembleru objevuje v hlavičce třeba takhle:

- magic number: `0x1BADB002`
- flags
- checksum

Ta hodnota se často opakuje nebo kopíruje, protože je prostě klíčová pro identifikaci kernelu.

---

## Cíl

Naučit se:
- boot proces
- kernel bez OS
- low-level programování
