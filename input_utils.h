// Author: CYBER JAY
// Advanced helper functions for robust user input and validation

#ifndef INPUT_UTILS_H
#define INPUT_UTILS_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Function to read a string safely and remove the newline character
void read_string(char *buffer, int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}

// Function to read an integer safely
// Returns 1 on success, 0 on failure
int read_int(int *val) {
    char buffer[100];
    read_string(buffer, sizeof(buffer));
    char *endptr;
    *val = strtol(buffer, &endptr, 10);

    // Check if conversion was successful and the entire string was consumed
    if (endptr == buffer || *endptr != '\0') {
        return 0; // Invalid input
    }
    return 1;
}

// Function to read a float safely
// Returns 1 on success, 0 on failure
int read_float(float *val) {
    char buffer[100];
    read_string(buffer, sizeof(buffer));
    char *endptr;
    *val = strtof(buffer, &endptr);

    // Check if conversion was successful and the entire string was consumed
    if (endptr == buffer || *endptr != '\0') {
        return 0; // Invalid input
    }
    return 1;
}

// Function to validate a date in YYYY-MM-DD format
// Returns 1 if valid, 0 otherwise
int is_valid_date(const char *date_str) {
    int year, month, day;
    if (sscanf(date_str, "%d-%d-%d", &year, &month, &day) != 3) {
        return 0;
    }

    if (year < 1900 || year > 2100) return 0;
    if (month < 1 || month > 12) return 0;
    if (day < 1 || day > 31) return 0;

    // Check for months with 30 days
    if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) {
        return 0;
    }

    // Check for February and leap years
    if (month == 2) {
        int is_leap = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
        if (is_leap && day > 29) {
            return 0;
        }
        if (!is_leap && day > 28) {
            return 0;
        }
    }

    // Check that there are no trailing characters
    char check[2];
    if (sscanf(date_str, "%d-%d-%d%1s", &year, &month, &day, check) != 3) return 0;

    return 1;
}

#endif // INPUT_UTILS_H