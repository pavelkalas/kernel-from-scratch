#include "flox_helper.h"

void kernel_main() {
    cls();
    set_colors(COLOR_WHITE, COLOR_BLACK);

    println("Hello, world! - Thanks for visiting my github.com/pavelkalas");
    println("");
    print("Enter text: ");

    char name[256];
    readln(name, 64);

    print("Text you entered: ");
    println(name);

    while (1) {
        __asm__("hlt");
    }
}
