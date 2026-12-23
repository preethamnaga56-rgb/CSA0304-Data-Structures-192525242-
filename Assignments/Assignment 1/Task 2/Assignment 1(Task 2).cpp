
#include <stdio.h>
#include <string.h>

#define MAX_RECORDS 10
#define NAME_SIZE 30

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
    float total;
} StudentBill;

/* Print raw meal records */
void print_records(const MealRecord records[], int count)
{
    int i;

    printf("\n========== RAW MEAL RECORDS ==========\n");
    printf("%-8s %-15s %-8s %-8s %-10s\n",
           "ID", "Name", "Meal", "Qty", "Rate");

    for (i = 0; i < count; i++) {
        printf("%-8d %-15s %-8c %-8d Rs. %.2f\n",
               records[i].id,
               records[i].name,
               records[i].meal,
               records[i].qty,
               records[i].rate);
    }
}

/* Calculate the total bill for each student */
int compute_bills(const MealRecord records[], int count,
                  StudentBill bills[])
{
    int students = 0;

    for (int i = 0; i < count; i++) {
        int j;

        /* Find the student's existing bill */
        for (j = 0; j < students; j++) {
            if (bills[j].id == records[i].id)
                break;
        }

        /* Create a new bill if this is a new student */
        if (j == students) {
            bills[j].id = records[i].id;
            strcpy(bills[j].name, records[i].name);
            bills[j].total = 0.0f;
            students++;
        }

        /* Add the cost of this meal */
        bills[j].total += records[i].qty * records[i].rate;
    }

    return students;
}

/* Display bills and find the highest bill */
void print_bills(const StudentBill bills[], int students)
{
    if (students == 0) {
        printf("\nNo student records available.\n");
        return;
    }

    int highest = 0;

    printf("\n========== STUDENT BILLS ==========\n");
    printf("%-8s %-15s %-12s\n",
           "ID", "Name", "Total Bill");

    for (int i = 0; i < students; i++) {
        printf("%-8d %-15s Rs. %.2f\n",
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
    const MealRecord records[MAX_RECORDS] = {
        {101, "Rahul", 'B', 2, 40.0f},
        {102, "Arun",  'L', 1, 70.0f},
        {101, "Rahul", 'L', 1, 80.0f},
        {103, "Priya", 'B', 2, 40.0f},
        {102, "Arun",  'D', 1, 60.0f},
        {101, "Rahul", 'D', 1, 50.0f},
        {104, "Kiran", 'L', 2, 70.0f},
        {103, "Priya", 'D', 1, 60.0f},
        {104, "Kiran", 'B', 1, 40.0f},
        {102, "Arun",  'B', 1, 40.0f}
    };

    StudentBill bills[MAX_RECORDS];

    print_records(records, MAX_RECORDS);

    int students = compute_bills(records, MAX_RECORDS, bills);

    print_bills(bills, students);

    return 0;
}

