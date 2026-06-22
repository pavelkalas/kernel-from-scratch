#ifndef FLOX_HELPER_H
#define FLOX_HELPER_H

// ==================== KONSTANTY ====================
#define VIDEO_MEMORY 0xb8000
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

// Barvy (pro foreground i background)
#define COLOR_BLACK         0x00
#define COLOR_BLUE          0x01
#define COLOR_GREEN         0x02
#define COLOR_CYAN          0x03
#define COLOR_RED           0x04
#define COLOR_MAGENTA       0x05
#define COLOR_BROWN         0x06
#define COLOR_LIGHT_GRAY    0x07
#define COLOR_DARK_GRAY     0x08
#define COLOR_LIGHT_BLUE    0x09
#define COLOR_LIGHT_GREEN   0x0A
#define COLOR_LIGHT_CYAN    0x0B
#define COLOR_LIGHT_RED     0x0C
#define COLOR_LIGHT_MAGENTA 0x0D
#define COLOR_YELLOW        0x0E
#define COLOR_WHITE         0x0F

// ==================== OVLÁDÁNÍ OBRAZOVKY ====================
void cls(void);                                     // Vymaže obrazovku
void set_fg(unsigned char color);                   // Nastaví barvu textu
void set_bg(unsigned char color);                   // Nastaví barvu pozadí
void set_colors(unsigned char fg, unsigned char bg);// Nastaví obě barvy
void gotoxy(int row, int col);                      // Přesune kurzor
void getxy(int *row, int *col);                     // Zjistí pozici kurzoru

// ==================== VÝPIS ====================
void putch(char c);                                 // Vypíše jeden znak
void print(const char *str);                        // Vypíše text
void println(const char *str);                      // Vypíše text a odřádkuje
void print_int(int num);                            // Vypíše celé číslo
void print_hex(unsigned int num);                   // Vypíše hexadecimálně
void print_color(const char *str, unsigned char fg, unsigned char bg); // Barevný text

// ==================== VSTUP Z KLAVESNICE ====================
char getch(void);                                   // Načte jeden znak (čeká)
void readln(char *buffer, int maxLen);              // Načte celý řádek

// ==================== SOUBOROVÝ SYSTÉM (RAM DISK) ====================
void fs_init(void);                                 // Inicializace
int  fs_create(const char *name);                   // Vytvoří soubor
int  fs_delete(const char *name);                   // Smaže soubor
int  fs_find(const char *name);                     // Najde soubor (vrátí ID)
int  fs_write(const char *name, const char *data, int size); // Zápis
int  fs_read(const char *name, char *buffer, int maxSize);   // Čtení
void fs_dir(void);                                  // Výpis adresáře
int  fs_size(const char *name);                     // Velikost souboru

// ==================== KONVERZE ====================
int  atoi(const char *str);                         // Řetězec → integer
void itoa(int num, char *buffer);                   // Integer → řetězec

#endif
