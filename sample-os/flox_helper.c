#include "flox_helper.h"

static char *video = (char*)VIDEO_MEMORY;
static int cursor_row = 0;
static int cursor_col = 0;
static unsigned char current_fg = COLOR_WHITE;
static unsigned char current_bg = COLOR_BLACK;

// Pomocné funkce pro práci s porty
static unsigned char inb(unsigned short port) {
    unsigned char result;
    __asm__ volatile ("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

static void outb(unsigned short port, unsigned char data) {
    __asm__ volatile ("outb %0, %1" : : "a"(data), "Nd"(port));
}

// ---------- Obrazovka ----------
void cls(void) {
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT * 2; i++) {
        video[i] = 0;
    }
    cursor_row = 0;
    cursor_col = 0;
}

void set_fg(unsigned char color) {
    current_fg = color;
}

void set_bg(unsigned char color) {
    current_bg = color;
}

void set_colors(unsigned char fg, unsigned char bg) {
    current_fg = fg;
    current_bg = bg;
}

void gotoxy(int row, int col) {
    if (row >= 0 && row < SCREEN_HEIGHT && col >= 0 && col < SCREEN_WIDTH) {
        cursor_row = row;
        cursor_col = col;
    }
}

void getxy(int *row, int *col) {
    *row = cursor_row;
    *col = cursor_col;
}

// ---------- Výpis ----------
void putch(char c) {
    if (c == '\n') {
        cursor_row++;
        cursor_col = 0;
        if (cursor_row >= SCREEN_HEIGHT) {
            cursor_row = SCREEN_HEIGHT - 1;
        }
        return;
    }

    if (cursor_col >= SCREEN_WIDTH) {
        cursor_col = 0;
        cursor_row++;
        if (cursor_row >= SCREEN_HEIGHT) {
            cursor_row = SCREEN_HEIGHT - 1;
        }
    }

    int pos = (cursor_row * SCREEN_WIDTH + cursor_col) * 2;
    video[pos] = c;
    video[pos + 1] = (current_bg << 4) | current_fg;
    cursor_col++;
}

void print(const char *str) {
    for (int i = 0; str[i] != 0; i++) {
        putch(str[i]);
    }
}

void println(const char *str) {
    print(str);
    putch('\n');
}

void print_int(int num) {
    if (num == 0) {
        putch('0');
        return;
    }

    if (num < 0) {
        putch('-');
        num = -num;
    }

    char buffer[12];
    int i = 0;
    while (num > 0) {
        buffer[i++] = '0' + (num % 10);
        num /= 10;
    }

    for (int j = i - 1; j >= 0; j--) {
        putch(buffer[j]);
    }
}

void print_hex(unsigned int num) {
    print("0x");
    char hex_chars[] = "0123456789ABCDEF";

    for (int i = 7; i >= 0; i--) {
        int nibble = (num >> (i * 4)) & 0xF;
        putch(hex_chars[nibble]);
    }
}

void print_color(const char *str, unsigned char fg, unsigned char bg) {
    unsigned char old_fg = current_fg;
    unsigned char old_bg = current_bg;
    set_colors(fg, bg);
    print(str);
    set_colors(old_fg, old_bg);
}

// ---------- Klávesnice ----------
char getch(void) {
    while (1) {
        unsigned char status = inb(0x64);

        if (status & 0x01) {
            unsigned char scancode = inb(0x60);

            const char scancode_to_ascii[] = {
                0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
                '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
                0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
                0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/',
                0, '*', 0, ' '
            };

            if (!(scancode & 0x80) && scancode < sizeof(scancode_to_ascii)) {
                char ascii = scancode_to_ascii[scancode];
                if (ascii != 0) {
                    return ascii;
                }
            }
        }
    }
}

void readln(char *buffer, int maxLen) {
    int i = 0;
    while (1) {
        char c = getch();

        if (c == '\n') {
            buffer[i] = '\0';
            putch('\n');
            break;
        }

        if (c == '\b') {
            if (i > 0) {
                i--;
                cursor_col--;
                if (cursor_col < 0) {
                    cursor_col = 0;
                }
                int pos = (cursor_row * SCREEN_WIDTH + cursor_col) * 2;
                video[pos] = ' ';
                video[pos + 1] = (current_bg << 4) | current_fg;
            }
            continue;
        }

        if (i < maxLen - 1) {
            buffer[i++] = c;
            putch(c);
        }
    }
}

// ---------- Souborový systém (RAM disk) ----------
#define MAX_FILES 64
#define MAX_FILENAME 32
#define MAX_FILE_SIZE 4096

typedef struct {
    char name[MAX_FILENAME];
    char data[MAX_FILE_SIZE];
    int size;
    int used;
} File;

static File files[MAX_FILES];

void fs_init(void) {
    for (int i = 0; i < MAX_FILES; i++) {
        files[i].used = 0;
        files[i].size = 0;
        files[i].name[0] = '\0';
    }
}

int fs_create(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!files[i].used) {
            int j = 0;
            while (name[j] != '\0' && j < MAX_FILENAME - 1) {
                files[i].name[j] = name[j];
                j++;
            }
            files[i].name[j] = '\0';
            files[i].size = 0;
            files[i].used = 1;
            return i;
        }
    }
    return -1;
}

int fs_delete(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].used) {
            int j = 0;
            while (files[i].name[j] != '\0' && name[j] != '\0' && files[i].name[j] == name[j]) {
                j++;
            }
            if (files[i].name[j] == '\0' && name[j] == '\0') {
                files[i].used = 0;
                files[i].size = 0;
                files[i].name[0] = '\0';
                return i;
            }
        }
    }
    return -1;
}

int fs_find(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].used) {
            int j = 0;
            while (files[i].name[j] != '\0' && name[j] != '\0' && files[i].name[j] == name[j]) {
                j++;
            }
            if (files[i].name[j] == '\0' && name[j] == '\0') {
                return i;
            }
        }
    }
    return -1;
}

int fs_write(const char *name, const char *data, int size) {
    int id = fs_find(name);
    if (id == -1) {
        id = fs_create(name);
        if (id == -1) return -1;
    }

    if (size > MAX_FILE_SIZE) size = MAX_FILE_SIZE;

    for (int i = 0; i < size; i++) {
        files[id].data[i] = data[i];
    }
    files[id].size = size;
    return size;
}

int fs_read(const char *name, char *buffer, int maxSize) {
    int id = fs_find(name);
    if (id == -1) return -1;

    int size = files[id].size;
    if (size > maxSize) size = maxSize;

    for (int i = 0; i < size; i++) {
        buffer[i] = files[id].data[i];
    }
    return size;
}

void fs_dir(void) {
    println("=== SOUBORY ===");
    int count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].used) {
            print("  ");
            print(files[i].name);
            print(" (");
            print_int(files[i].size);
            println(" B)");
            count++;
        }
    }
    if (count == 0) {
        println("  (prazdny adresar)");
    }
    println("================");
}

int fs_size(const char *name) {
    int id = fs_find(name);
    if (id == -1) return -1;
    return files[id].size;
}

// ---------- Konverze ----------
int atoi(const char *str) {
    int result = 0;
    int sign = 1;
    int i = 0;

    if (str[0] == '-') {
        sign = -1;
        i = 1;
    }

    while (str[i] != '\0') {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return result * sign;
}

void itoa(int num, char *buffer) {
    if (num == 0) {
        buffer[0] = '0';
        buffer[1] = '\0';
        return;
    }

    int i = 0;
    int sign = num;
    if (num < 0) num = -num;

    while (num > 0) {
        buffer[i++] = '0' + (num % 10);
        num /= 10;
    }

    if (sign < 0) {
        buffer[i++] = '-';
    }

    buffer[i] = '\0';

    for (int j = 0; j < i / 2; j++) {
        char temp = buffer[j];
        buffer[j] = buffer[i - j - 1];
        buffer[i - j - 1] = temp;
    }
}
