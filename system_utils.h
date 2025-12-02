// Author: CYBER JAY
// Helper functions for UI and system interactions

#ifndef SYSTEM_UTILS_H
#define SYSTEM_UTILS_H

#include <stdio.h>
#include <stdlib.h>

// ANSI Color Codes for a more advanced UI
#define COLOR_RESET   "\x1b[0m"
#define COLOR_RED     "\x1b[31m"
#define COLOR_GREEN   "\x1b[32m"
#define COLOR_YELLOW  "\x1b[33m"
#define COLOR_BLUE    "\x1b[34m"
#define COLOR_MAGENTA "\x1b[35m"
#define COLOR_CYAN    "\x1b[36m"
#define COLOR_WHITE   "\x1b[37m"
#define STYLE_BOLD    "\x1b[1m"

// Function to clear the console screen
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Function to pause execution and wait for user to press Enter
void press_enter_to_continue() {
    printf("\n%sPress Enter to continue...%s", COLOR_CYAN, COLOR_RESET);
    while (getchar() != '\n'); // Clear the input buffer
    getchar(); // Wait for Enter
}

#endif // SYSTEM_UTILS_H
