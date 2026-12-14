#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 90
#define MIN_INTERNAL 20.0
#define MIN_ATTENDANCE 75.0

struct Student
{
    char name[50];
    char rollNo[20];
    float ia1, ia2, assignment;
    float attendance;
    float internalMarks;
    int eligible;
};

// Function declarations
void enterMarks(struct Student students[], int n);
void calculateInternalMarks(struct Student students[], int n);
void checkEligibility(struct Student students[], int n);
void listDetainedStudents(struct Student students[], int n);
void listStudentsJustBelowLimit(struct Student students[], int n);

int main()
{
    struct Student students[MAX_STUDENTS];
    int n;

    printf("====================================\n");
    printf(" INTERNAL MARKS AND EXAM ELIGIBILITY\n");
    printf("====================================\n");

    printf("Enter number of students (maximum 90): ");
    scanf("%d", &n);

    if (n < 1 || n > MAX_STUDENTS)
    {
        printf("Invalid number of students!\n");
        return 1;
    }

    // Function 1: Enter student details and marks
    enterMarks(students, n);

    // Function 2: Calculate internal marks
    calculateInternalMarks(students, n);

    // Function 3: Check exam eligibility
    checkEligibility(students, n);

    // Function 4: Display detained students
    listDetainedStudents(students, n);

    // Level-up feature
    listStudentsJustBelowLimit(students, n);

    return 0;
}

// Function 1: Enter marks and attendance
void enterMarks(struct Student students[], int n)
{
    int i;

    printf("\n--- ENTER STUDENT DETAILS ---\n");

    for (i = 0; i < n; i++)
    {
        printf("\nStudent %d\n", i + 1);

        printf("Enter student name: ");
        scanf(" %49[^\n]", students[i].name);

        printf("Enter roll number: ");
        scanf("%19s", students[i].rollNo);

        do
        {
            printf("Enter IA1 marks (out of 25): ");
            scanf("%f", &students[i].ia1);
        }
        while (students[i].ia1 < 0 || students[i].ia1 > 25);

        do
        {
            printf("Enter IA2 marks (out of 25): ");
            scanf("%f", &students[i].ia2);
        }
        while (students[i].ia2 < 0 || students[i].ia2 > 25);

        do
        {
            printf("Enter assignment marks (out of 10): ");
            scanf("%f", &students[i].assignment);
        }
        while (students[i].assignment < 0 ||
               students[i].assignment > 10);

        do
        {
            printf("Enter attendance percentage: ");
            scanf("%f", &students[i].attendance);
        }
        while (students[i].attendance < 0 ||
               students[i].attendance > 100);
    }
}

// Function 2: Calculate internal marks using best of two tests
void calculateInternalMarks(struct Student students[], int n)
{
    int i;
    float bestTest;

    for (i = 0; i < n; i++)
    {
        if (students[i].ia1 > students[i].ia2)
            bestTest = students[i].ia1;
        else
            bestTest = students[i].ia2;

        students[i].internalMarks =
            (bestTest / 25.0) * 40.0 +
            students[i].assignment;
    }

    printf("\nInternal marks calculated successfully!\n");
}

// Function 3: Check attendance and marks eligibility
void checkEligibility(struct Student students[], int n)
{
    int i;

    printf("\n--- EXAM ELIGIBILITY REPORT ---\n");

    printf("%-15s %-12s %-12s %-15s\n",
           "Name", "Roll No", "Internal", "Eligibility");

    for (i = 0; i < n; i++)
    {
        if (students[i].internalMarks >= MIN_INTERNAL &&
            students[i].attendance >= MIN_ATTENDANCE)
        {
            students[i].eligible = 1;
            printf("%-15s %-12s %-12.2f ELIGIBLE\n",
                   students[i].name,
                   students[i].rollNo,
                   students[i].internalMarks);
        }
        else
        {
            students[i].eligible = 0;
            printf("%-15s %-12s %-12.2f DETAINED\n",
                   students[i].name,
                   students[i].rollNo,
                   students[i].internalMarks);
        }
    }
}

// Function 4: List detained students with reasons
void listDetainedStudents(struct Student students[], int n)
{
    int i, found = 0;

    printf("\n--- DETAINED STUDENTS AND REASONS ---\n");

    for (i = 0; i < n; i++)
    {
        if (students[i].eligible == 0)
        {
            found = 1;

            printf("\nName: %s", students[i].name);
            printf("\nRoll Number: %s", students[i].rollNo);
            printf("\nStatus: DETAINED");
            
            if (students[i].internalMarks < MIN_INTERNAL)
                printf("\nReason: Insufficient internal marks");

            if (students[i].attendance < MIN_ATTENDANCE)
                printf("\nReason: Attendance below 75%%");

            printf("\n");
        }
    }

    if (found == 0)
        printf("No detained students.\n");
}

// Level-up: List students just below eligibility limits
void listStudentsJustBelowLimit(struct Student students[], int n)
{
    int i, found = 0;

    printf("\n--- STUDENTS JUST BELOW ELIGIBILITY LIMIT ---\n");

    for (i = 0; i < n; i++)
    {
        if (students[i].eligible == 0 &&
            ((students[i].internalMarks >= 15 &&
              students[i].internalMarks < MIN_INTERNAL) ||
             (students[i].attendance >= 70 &&
              students[i].attendance < MIN_ATTENDANCE)))
        {
            found = 1;

            printf("\nName: %s", students[i].name);
            printf("\nRoll Number: %s", students[i].rollNo);
            printf("\nInternal Marks: %.2f",
                   students[i].internalMarks);
            printf("\nAttendance: %.2f%%",
                   students[i].attendance);
            printf("\n");
        }
    }

    if (found == 0)
        printf("No students are just below the eligibility limit.\n");
}