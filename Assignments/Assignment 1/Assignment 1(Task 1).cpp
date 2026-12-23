
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#define MAX_RECORDS 100000
#define NAME_SIZE 30
#define LINE_SIZE 256

/* Task 1: Structure definition */
typedef struct {
    int id;
    char name[NAME_SIZE];
    char meal;
    int qty;
    float rate;
} MealRecord;

typedef struct {
    int id;
    char name[NAME_SIZE];
    double total;
} StudentBill;

/* Check whether the meal type is valid */
int valid_meal(char meal)
{
    return meal == 'B' || meal == 'L' || meal == 'D';
}

/* Task 1: Read and validate records */
int read_records(const char *filename, MealRecord records[])
{
    FILE *fp = fopen(filename, "r");

    if (fp == NULL) {
        perror("Cannot open mess.txt");
        return -1;
    }

    char line[LINE_SIZE];
    int line_no = 0;
    int count = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        line_no++;

        /* Detect lines longer than the input buffer */
        if (strchr(line, '\n') == NULL && !feof(fp)) {
            int ch;
            while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
                /* Discard the remainder of the line */
            }
            printf("Malformed line %d: line too long\n", line_no);
            continue;
        }

        /* Ignore blank lines */
        if (strspn(line, " \t\r\n") == strlen(line))
            continue;

        int id, qty;
        char name[100], meal, extra;
        float rate;

        /* A sixth field indicates extra unwanted data */
        int fields = sscanf(line, " %d %99s %c %d %f %c",
                            &id, name, &meal, &qty, &rate, &extra);

        if (fields != 5 ||
            strlen(name) >= NAME_SIZE ||
            !valid_meal(meal) ||
            qty < 0 || rate < 0.0f) {
            printf("Malformed line %d: %s", line_no, line);

            if (strchr(line, '\n') == NULL)
                printf("\n");

            continue;
        }

        if (count >= MAX_RECORDS) {
            printf("Record limit reached.\n");
            break;
        }

        records[count].id = id;
        strcpy(records[count].name, name);
        records[count].meal = meal;
        records[count].qty = qty;
        records[count].rate = rate;
        count++;
    }

    fclose(fp);
    return count;
}

/* Task 2: Print the raw records */
void print_records(const MealRecord records[], int count)
{
    printf("\n========== RAW MEAL RECORDS ==========\n");
    printf("%-8s %-20s %-8s %-8s %-10s\n",
           "ID", "Name", "Meal", "Qty", "Rate");

    for (int i = 0; i < count; i++) {
        printf("%-8d %-20s %-8c %-8d %-10.2f\n",
               records[i].id,
               records[i].name,
               records[i].meal,
               records[i].qty,
               records[i].rate);
    }
}

/* Task 2: Calculate each student's total bill */
int compute_bills(const MealRecord records[], int count,
                  StudentBill bills[])
{
    int students = 0;

    for (int i = 0; i < count; i++) {
        int j;

        for (j = 0; j < students; j++) {
            if (bills[j].id == records[i].id)
                break;
        }

        if (j == students) {
            bills[j].id = records[i].id;
            strcpy(bills[j].name, records[i].name);
            bills[j].total = 0.0;
            students++;
        }

        bills[j].total +=
            (double)records[i].qty * records[i].rate;
    }

    return students;
}

/* Task 2: Print bills and find the highest-bill student */
void print_bills(const StudentBill bills[], int students)
{
    if (students == 0) {
        printf("\nNo valid student records found.\n");
        return;
    }

    printf("\n========== STUDENT BILLS ==========\n");
    printf("%-8s %-20s %-12s\n",
           "ID", "Name", "Total Bill");

    int highest = 0;

    for (int i = 0; i < students; i++) {
        printf("%-8d %-20s Rs. %-9.2f\n",
               bills[i].id,
               bills[i].name,
               bills[i].total);

        if (bills[i].total > bills[highest].total)
            highest = i;
    }

    printf("\n========== HIGHEST BILL ==========\n");
    printf("Student ID : %d\n", bills[highest].id);
    printf("Name       : %s\n", bills[highest].name);
    printf("Total Bill : Rs. %.2f\n", bills[highest].total);
}

int main(void)
{
    static MealRecord records[MAX_RECORDS];
    static StudentBill bills[MAX_RECORDS];

    int count = read_records("mess.txt", records);

    if (count < 0)
        return EXIT_FAILURE;

    printf("Valid records read: %d\n", count);

    print_records(records, count);

    int students = compute_bills(records, count, bills);
    print_bills(bills, students);

    return EXIT_SUCCESS;
}

