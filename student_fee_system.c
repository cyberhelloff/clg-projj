// Author: CYBER JAY
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "system_utils.h"
#include "input_utils.h"

// Maximum number of students, fees, and payments the system can handle
#define MAX_STUDENTS 1000
#define MAX_FEES 5000
#define MAX_PAYMENTS 10000

// Data structures
typedef struct {
    int id;
    char name[100];
    char class[50];
    char contact[100];
} Student;

typedef struct {
    int fee_id;
    int student_id;
    char fee_type[50];
    float amount;
    char due_date[20]; // Format: YYYY-MM-DD
    int status; // 0 = unpaid, 1 = paid
} Fee;

typedef struct {
    int payment_id;
    int student_id;
    float amount;
    char payment_date[20]; // Format: YYYY-MM-DD
    char payment_method[50];
} Payment;

// Global arrays to store data
Student students[MAX_STUDENTS];
Fee fees[MAX_FEES];
Payment payments[MAX_PAYMENTS];

// Counters for number of records
int student_count = 0;
int fee_count = 0;
int payment_count = 0;

// Function prototypes
void display_menu();
void add_student();
void remove_student();
void view_students();
void add_fee();
void view_fees();
void record_payment();
void view_payments();
void view_outstanding_fees();
void view_payment_history();
void save_data();
void load_data();
int get_next_student_id();
int get_next_fee_id();
int get_next_payment_id();
void get_current_date(char *date_str);
void print_header(const char* title);

int main() {
    load_data(); // Load existing data from files

    int choice;
    do {
        clear_screen();
        display_menu();
        printf("%sEnter your choice: %s", COLOR_CYAN, COLOR_RESET);
        
        // Robust input for menu choice
        char input[10];
        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%d", &choice) != 1) {
            choice = -1; // Invalid choice
        }

        clear_screen();
        switch(choice) {
            case 1:
                add_student();
                break;
            case 2:
                view_students();
                break;
            case 3: // Changed from 10 to 3
                remove_student();
                break;
            case 4: // Changed from 3 to 4
                add_fee();
                break;
            case 5: // Changed from 4 to 5
                view_fees();
                break;
            case 6: // Changed from 5 to 6
                record_payment();
                break;
            case 7: // Changed from 6 to 7
                view_payments();
                break;
            case 8: // Changed from 7 to 8
                view_outstanding_fees();
                break;
            case 9: // Changed from 8 to 9
                view_payment_history();
                break;
            case 10: // Changed from 9 to 10
                save_data();
                printf("Data saved successfully!\n");
                break;
            case 0:
                save_data();
                printf("Exiting system. Data saved.\n");
                break;
            default:
                printf("%sInvalid choice. Please try again.%s\n", COLOR_RED, COLOR_RESET);
        }

        if (choice != 0) {
            press_enter_to_continue();
        }
    } while(choice != 0);

    return 0;
}

// Display the main menu
void display_menu() {
    print_header("STUDENT FEE COLLECTION & PAYMENT TRACKING SYSTEM");
    printf("%s%s.-----------------------------------------------------------.%s\n", STYLE_BOLD, COLOR_YELLOW, COLOR_RESET);
    printf("%s%s| %sStudent Management%-19s %s| %sFee & Payment Management%-15s %s|\n", STYLE_BOLD, COLOR_YELLOW, COLOR_CYAN, "", COLOR_CYAN, "", COLOR_YELLOW);
    printf("%s%s|-----------------------------------|---------------------------|%s\n", STYLE_BOLD, COLOR_YELLOW, COLOR_RESET);
    printf("%s%s|%s 1. Add Student                 %s|%s 6. Record Payment         %s|\n", STYLE_BOLD, COLOR_YELLOW, COLOR_WHITE, COLOR_YELLOW, COLOR_WHITE, COLOR_YELLOW);
    printf("%s%s|%s 2. View Students               %s|%s 7. View Payments          %s|\n", STYLE_BOLD, COLOR_YELLOW, COLOR_WHITE, COLOR_YELLOW, COLOR_WHITE, COLOR_YELLOW);
    printf("%s%s|%s 3. Remove Student              %s|%s 8. View Outstanding Fees  %s|\n", STYLE_BOLD, COLOR_YELLOW, COLOR_WHITE, COLOR_YELLOW, COLOR_WHITE, COLOR_YELLOW);
    printf("%s%s|%s 4. Add Fee                     %s|%s 9. View Payment History   %s|\n", STYLE_BOLD, COLOR_YELLOW, COLOR_WHITE, COLOR_YELLOW, COLOR_WHITE, COLOR_YELLOW);
    printf("%s%s|%s 5. View Fees                   %s|                           %s|\n", STYLE_BOLD, COLOR_YELLOW, COLOR_WHITE, COLOR_YELLOW, COLOR_YELLOW);
    printf("%s%s|-----------------------------------|---------------------------|%s\n", STYLE_BOLD, COLOR_YELLOW, COLOR_RESET);
    printf("%s%s| %sSystem Operations%-22s %s| %sExit%-25s %s|\n", STYLE_BOLD, COLOR_YELLOW, COLOR_CYAN, "", COLOR_CYAN, "", COLOR_YELLOW);
    printf("%s%s|-----------------------------------|---------------------------|%s\n", STYLE_BOLD, COLOR_YELLOW, COLOR_RESET);
    printf("%s%s|%s 10. Save Data                  %s|%s 0. Exit                   %s|\n", STYLE_BOLD, COLOR_YELLOW, COLOR_WHITE, COLOR_YELLOW, COLOR_RED, COLOR_YELLOW);
    printf("%s%s'-----------------------------------------------------------'%s\n", STYLE_BOLD, COLOR_YELLOW, COLOR_RESET);
}

// Prints a standardized, colored header
void print_header(const char* title) {
    printf("\n%s%s=============================================================%s\n", STYLE_BOLD, COLOR_MAGENTA, COLOR_RESET);
    printf("%s%s                  %s%s\n", STYLE_BOLD, COLOR_MAGENTA, title, COLOR_RESET);
    printf("%s%s=============================================================%s\n", STYLE_BOLD, COLOR_MAGENTA, COLOR_RESET);
}

// Add a new student to the system
void add_student() {
    if (student_count >= MAX_STUDENTS) {
        printf("%sMaximum student limit reached!%s\n", COLOR_RED, COLOR_RESET);
        return;
    }

    Student new_student;
    new_student.id = get_next_student_id();

    printf("%sEnter student name: %s", COLOR_CYAN, COLOR_RESET);
    read_string(new_student.name, sizeof(new_student.name));

    printf("%sEnter student class: %s", COLOR_CYAN, COLOR_RESET);
    read_string(new_student.class, sizeof(new_student.class));

    printf("%sEnter contact information: %s", COLOR_CYAN, COLOR_RESET);
    read_string(new_student.contact, sizeof(new_student.contact));

    students[student_count] = new_student;
    student_count++;

    printf("%sStudent added successfully with ID: %d%s\n", COLOR_GREEN, new_student.id, COLOR_RESET);
}

// Remove a student and all their associated data
void remove_student() {
    int student_id;
    printf("%sEnter student ID to remove: %s", COLOR_CYAN, COLOR_RESET);
    if (!read_int(&student_id)) {
        printf("%sInvalid input. Please enter a numeric ID.%s\n", COLOR_RED, COLOR_RESET);
        return;
    }

    int student_index = -1;
    for (int i = 0; i < student_count; i++) {
        if (students[i].id == student_id) {
            student_index = i;
            break;
        }
    }

    if (student_index == -1) {
        printf("%sStudent with ID %d not found!%s\n", COLOR_RED, student_id, COLOR_RESET);
        return;
    }

    // Confirmation
    char confirmation[10];
    printf("%sAre you sure you want to remove student '%s' (ID: %d)?%s\n", COLOR_YELLOW, students[student_index].name, student_id, COLOR_RESET);
    printf("%sThis will also remove all their associated fees and payments.%s\n", COLOR_YELLOW, COLOR_RESET);
    printf("%s> Type 'yes' to confirm: %s", COLOR_YELLOW, COLOR_RESET);
    read_string(confirmation, sizeof(confirmation));

    if (strcmp(confirmation, "yes") != 0) {
        printf("%sRemoval cancelled.%s\n", COLOR_YELLOW, COLOR_RESET);
        return;
    }

    // --- CASCADING DELETE ---

    // 1. Remove associated fees
    int i = 0;
    while (i < fee_count) {
        if (fees[i].student_id == student_id) {
            // Shift all subsequent fees left
            for (int j = i; j < fee_count - 1; j++) {
                fees[j] = fees[j + 1];
            }
            fee_count--;
            // Do not increment i, as the new element at index i needs to be checked
        } else {
            i++;
        }
    }

    // 2. Remove associated payments
    i = 0;
    while (i < payment_count) {
        if (payments[i].student_id == student_id) {
            // Shift all subsequent payments left
            for (int j = i; j < payment_count - 1; j++) {
                payments[j] = payments[j + 1];
            }
            payment_count--;
        } else {
            i++;
        }
    }

    // 3. Remove the student
    // Shift all subsequent students left
    for (int i = student_index; i < student_count - 1; i++) {
        students[i] = students[i + 1];
    }
    student_count--;

    printf("%sStudent and all associated records removed successfully.%s\n", COLOR_GREEN, COLOR_RESET);
}

// View all students in the system
void view_students() {
    if (student_count == 0) {
        printf("%sNo students found.%s\n", COLOR_YELLOW, COLOR_RESET);
        return;
    }

    print_header("STUDENT LIST");
    printf("%s%-5s %-30s %-15s %-20s%s\n", STYLE_BOLD, "ID", "Name", "Class", "Contact", COLOR_RESET);
    printf("------------------------------------------------------------------\n");

    for (int i = 0; i < student_count; i++) {
        printf("%-5d %-30s %-15s %-20s\n",
               students[i].id,
               students[i].name,
               students[i].class,
               students[i].contact);
    }
}

// Add a fee for a student
void add_fee() {
    if (fee_count >= MAX_FEES) {
        printf("%sMaximum fee limit reached!%s\n", COLOR_RED, COLOR_RESET);
        return;
    }

    int student_id;
    printf("%sEnter student ID: %s", COLOR_CYAN, COLOR_RESET);
    if (!read_int(&student_id)) {
        printf("%sInvalid input. Please enter a numeric ID.%s\n", COLOR_RED, COLOR_RESET);
        return;
    }
    
    // Check if student exists
    int student_found = 0;
    for (int i = 0; i < student_count; i++) {
        if (students[i].id == student_id) {
            student_found = 1;
            break;
        }
    }

    if (!student_found) {
        printf("%sStudent with ID %d not found!%s\n", COLOR_RED, student_id, COLOR_RESET);
        return;
    }

    Fee new_fee;
    new_fee.fee_id = get_next_fee_id();
    new_fee.student_id = student_id;
    new_fee.status = 0; // Unpaid by default

    printf("%sEnter fee type (e.g., Tuition, Library, Sports): %s", COLOR_CYAN, COLOR_RESET);
    read_string(new_fee.fee_type, sizeof(new_fee.fee_type));

    printf("%sEnter fee amount: %s", COLOR_CYAN, COLOR_RESET);
    if (!read_float(&new_fee.amount) || new_fee.amount < 0) {
        printf("%sInvalid amount entered.%s\n", COLOR_RED, COLOR_RESET);
        return;
    }

    do {
        printf("%sEnter due date (YYYY-MM-DD): %s", COLOR_CYAN, COLOR_RESET);
        read_string(new_fee.due_date, sizeof(new_fee.due_date));
        if (!is_valid_date(new_fee.due_date)) {
            printf("%sInvalid date format or value. Please use YYYY-MM-DD.%s\n", COLOR_RED, COLOR_RESET);
        }
    } while (!is_valid_date(new_fee.due_date));

    fees[fee_count] = new_fee;
    fee_count++;

    printf("%sFee added successfully with ID: %d%s\n", COLOR_GREEN, new_fee.fee_id, COLOR_RESET);
}

// View all fees in the system
void view_fees() {
    if (fee_count == 0) {
        printf("%sNo fees found.%s\n", COLOR_YELLOW, COLOR_RESET);
        return;
    }

    print_header("FEE LIST");
    printf("%s%-8s %-10s %-20s %-10s %-12s %-8s%s\n",
           STYLE_BOLD, "Fee ID", "Student ID", "Type", "Amount", "Due Date", "Status", COLOR_RESET);
    printf("------------------------------------------------------------------\n");

    for (int i = 0; i < fee_count; i++) {
        char status_str[10];
        const char* status_color = fees[i].status ? COLOR_GREEN : COLOR_RED;
        strcpy(status_str, fees[i].status ? "Paid" : "Unpaid");
        printf("%-8d %-10d %-20s %-10.2f %-12s %s%-8s%s\n",
               fees[i].fee_id,
               fees[i].student_id,
               fees[i].fee_type,
               fees[i].amount,
               fees[i].due_date,
               status_str);
    }
}

// Record a payment for a student
void record_payment() {
    if (payment_count >= MAX_PAYMENTS) {
        printf("%sMaximum payment limit reached!%s\n", COLOR_RED, COLOR_RESET);
        return;
    }

    int student_id;
    printf("%sEnter student ID: %s", COLOR_CYAN, COLOR_RESET);
    if (!read_int(&student_id)) {
        printf("%sInvalid input. Please enter a numeric ID.%s\n", COLOR_RED, COLOR_RESET);
        return;
    }
    
    // Check if student exists
    int student_found = 0;
    for (int i = 0; i < student_count; i++) {
        if (students[i].id == student_id) {
            student_found = 1;
            break;
        }
    }

    if (!student_found) {
        printf("%sStudent with ID %d not found!%s\n", COLOR_RED, student_id, COLOR_RESET);
        return;
    }

    Payment new_payment;
    new_payment.payment_id = get_next_payment_id();
    new_payment.student_id = student_id;

    printf("%sEnter payment amount: %s", COLOR_CYAN, COLOR_RESET);
    if (!read_float(&new_payment.amount) || new_payment.amount <= 0) {
        printf("%sInvalid amount entered. Must be a positive number.%s\n", COLOR_RED, COLOR_RESET);
        return;
    }

    // Get current date
    get_current_date(new_payment.payment_date);

    printf("%sEnter payment method (e.g., Cash, Bank Transfer, Cheque): %s", COLOR_CYAN, COLOR_RESET);
    read_string(new_payment.payment_method, sizeof(new_payment.payment_method));

    payments[payment_count] = new_payment;
    payment_count++;

    // Update fee status if payment covers outstanding fees
    float total_paid = 0;
    for (int i = 0; i < payment_count; i++) {
        if (payments[i].student_id == student_id) {
            total_paid += payments[i].amount;
        }
    }

    float total_fees = 0;
    for (int i = 0; i < fee_count; i++) {
        if (fees[i].student_id == student_id) {
            total_fees += fees[i].amount;
        }
    }

    if (total_paid >= total_fees) {
        // Mark all fees as paid
        for (int i = 0; i < fee_count; i++) {
            if (fees[i].student_id == student_id) {
                fees[i].status = 1;
            }
        }
    }

    printf("%sPayment recorded successfully with ID: %d%s\n", COLOR_GREEN, new_payment.payment_id, COLOR_RESET);
}

// View all payments in the system
void view_payments() {
    if (payment_count == 0) {
        printf("%sNo payments found.%s\n", COLOR_YELLOW, COLOR_RESET);
        return;
    }

    print_header("PAYMENT LIST");
    printf("%s%-12s %-12s %-10s %-12s %-20s%s\n",
           STYLE_BOLD, "Payment ID", "Student ID", "Amount", "Date", "Method", COLOR_RESET);
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < payment_count; i++) {
        printf("%-12d %-12d %-10.2f %-12s %-20s\n",
               payments[i].payment_id,
               payments[i].student_id,
               payments[i].amount,
               payments[i].payment_date,
               payments[i].payment_method);
    }
}

// View outstanding fees for all students
void view_outstanding_fees() {
    print_header("OUTSTANDING FEES");
    printf("%s%-10s %-30s %-15s %-10s%s\n", STYLE_BOLD, "Student ID", "Name", "Fee Type", "Amount", COLOR_RESET);
    printf("------------------------------------------------------------------\n");

    int found = 0;
    for (int i = 0; i < fee_count; i++) {
        if (fees[i].status == 0) { // Unpaid
            // Find student name
            char student_name[100] = "Unknown";
            for (int j = 0; j < student_count; j++) {
                if (students[j].id == fees[i].student_id) {
                    strcpy(student_name, students[j].name);
                    break;
                }
            }

            printf("%-10d %-30s %-15s %-10.2f\n",
                   fees[i].student_id,
                   student_name,
                   fees[i].fee_type,
                   fees[i].amount);
            found = 1;
        }
    }

    if (!found) {
        printf("%sNo outstanding fees found.%s\n", COLOR_YELLOW, COLOR_RESET);
    }
}

// View payment history for a specific student
void view_payment_history() {
    int student_id;
    printf("%sEnter student ID to view payment history: %s", COLOR_CYAN, COLOR_RESET);
    if (!read_int(&student_id)) {
        printf("%sInvalid input. Please enter a numeric ID.%s\n", COLOR_RED, COLOR_RESET);
        return;
    }
    
    // Check if student exists
    int student_found = 0;
    char student_name[100];
    for (int i = 0; i < student_count; i++) {
        if (students[i].id == student_id) {
            student_found = 1;
            strcpy(student_name, students[i].name);
            break;
        }
    }

    if (!student_found) {
        printf("%sStudent with ID %d not found!%s\n", COLOR_RED, student_id, COLOR_RESET);
        return;
    }

    char header[200];
    sprintf(header, "PAYMENT HISTORY FOR %s (ID: %d)", student_name, student_id);
    print_header(header);

    printf("%s%-12s %-10s %-12s %-20s%s\n", STYLE_BOLD, "Payment ID", "Amount", "Date", "Method", COLOR_RESET);
    printf("----------------------------------------------------------\n");

    int found = 0;
    for (int i = 0; i < payment_count; i++) {
        if (payments[i].student_id == student_id) {
            printf("%-12d %-10.2f %-12s %-20s\n",
                   payments[i].payment_id,
                   payments[i].amount,
                   payments[i].payment_date,
                   payments[i].payment_method);
            found = 1;
        }
    }

    if (!found) {
        printf("%sNo payment history found for this student.%s\n", COLOR_YELLOW, COLOR_RESET);
    }

    // Also show fee summary
    float total_fees = 0, total_paid = 0;
    for (int i = 0; i < fee_count; i++) {
        if (fees[i].student_id == student_id) {
            total_fees += fees[i].amount;
        }
    }
    for (int i = 0; i < payment_count; i++) {
        if (payments[i].student_id == student_id) {
            total_paid += payments[i].amount;
        }
    }

    printf("\n%sFee Summary:%s\n", STYLE_BOLD, COLOR_RESET);
    printf("Total Fees:  %s%.2f%s\n", COLOR_YELLOW, total_fees, COLOR_RESET);
    printf("Total Paid:  %s%.2f%s\n", COLOR_GREEN, total_paid, COLOR_RESET);
    printf("Outstanding: %s%.2f%s\n", COLOR_RED, total_fees - total_paid, COLOR_RESET);
}

// Save data to files
void save_data() {
    // Save students
    FILE *student_file = fopen("students.dat", "wb");
    if (student_file != NULL) {
        fwrite(&student_count, sizeof(int), 1, student_file);
        fwrite(students, sizeof(Student), student_count, student_file);
        fclose(student_file);
    }

    // Save fees
    FILE *fee_file = fopen("fees.dat", "wb");
    if (fee_file != NULL) {
        fwrite(&fee_count, sizeof(int), 1, fee_file);
        fwrite(fees, sizeof(Fee), fee_count, fee_file);
        fclose(fee_file);
    }

    // Save payments
    FILE *payment_file = fopen("payments.dat", "wb");
    if (payment_file != NULL) {
        fwrite(&payment_count, sizeof(int), 1, payment_file);
        fwrite(payments, sizeof(Payment), payment_count, payment_file);
        fclose(payment_file);
    }
}

// Load data from files
void load_data() {
    // Load students
    FILE *student_file = fopen("students.dat", "rb");
    if (student_file != NULL) {
        fread(&student_count, sizeof(int), 1, student_file);
        fread(students, sizeof(Student), student_count, student_file);
        fclose(student_file);
    }

    // Load fees
    FILE *fee_file = fopen("fees.dat", "rb");
    if (fee_file != NULL) {
        fread(&fee_count, sizeof(int), 1, fee_file);
        fread(fees, sizeof(Fee), fee_count, fee_file);
        fclose(fee_file);
    }

    // Load payments
    FILE *payment_file = fopen("payments.dat", "rb");
    if (payment_file != NULL) {
        fread(&payment_count, sizeof(int), 1, payment_file);
        fread(payments, sizeof(Payment), payment_count, payment_file);
        fclose(payment_file);
    }
}

// Get next available student ID
int get_next_student_id() {
    int max_id = 0;
    for (int i = 0; i < student_count; i++) {
        if (students[i].id > max_id) {
            max_id = students[i].id;
        }
    }
    return max_id + 1;
}

// Get next available fee ID
int get_next_fee_id() {
    int max_id = 0;
    for (int i = 0; i < fee_count; i++) {
        if (fees[i].fee_id > max_id) {
            max_id = fees[i].fee_id;
        }
    }
    return max_id + 1;
}

// Get next available payment ID
int get_next_payment_id() {
    int max_id = 0;
    for (int i = 0; i < payment_count; i++) {
        if (payments[i].payment_id > max_id) {
            max_id = payments[i].payment_id;
        }
    }
    return max_id + 1;
}

// Get current date in YYYY-MM-DD format
void get_current_date(char *date_str) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(date_str, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}