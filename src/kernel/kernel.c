#include "screen.h"
#include "keyboard.h"
#include "printf.h"

static void initialize_screens(void) {
    screen_clear();

    // Screen 2:
    screen_switch(SECOND_SCREEN);
    screen_clear();
    screen_set_color(VGA_LIGHT_CYAN, VGA_BLACK);
    printk("[Second screen]\n");
    screen_set_color(VGA_LIGHT_GRAY, VGA_BLACK);

    // Screen 3:
    screen_switch(THIRD_SCREEN);
    screen_clear();
    screen_set_color(VGA_YELLOW, VGA_BLACK);
    printk("[Third screen]\n");
    screen_set_color(VGA_LIGHT_GRAY, VGA_BLACK);

    // Return to the original terminal
    screen_switch(SCREEN_TERMINAL);
}

void kernel_main(void) {
    initialize_screens();
    screen_set_color(VGA_LIGHT_GREEN, VGA_BLACK);
    printk("42\n");
    screen_set_color(VGA_LIGHT_GRAY, VGA_BLACK);
    while (1) {
        int character = keyboard_getchar();

        // Handle virtual screen shortcuts
        if (character == KEY_SCREEN_1) {
            screen_switch(SCREEN_TERMINAL);
            continue;
        }
        if (character == KEY_SCREEN_2) {
            screen_switch(SECOND_SCREEN);
            continue;
        }
        if (character == KEY_SCREEN_3) {
            screen_switch(THIRD_SCREEN);
            continue;
        }

        if (character > 0 && character <= 255)
            screen_write_char((char)character);
    }
}
