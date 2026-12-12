
#include <stdio.h>
#include <stdlib.h>

struct Student
{
    int roll;
    char name[50];
    float marks;
};

void addStudent()  //function definition for adding students
{
    FILE *fp;
    struct Student s;

    fp = fopen("students.txt", "a");

    if (fp == NULL)
    {
        perror("File opening failed");
        return;
    }

    printf("\nEnter roll number: ");
    scanf("%d", &s.roll);

    printf("Enter name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter marks: ");
    scanf("%f", &s.marks);

    fprintf(fp, "%d|%s|%.2f\n",
            s.roll, s.name, s.marks);

    fclose(fp);

    printf("\nRecord added successfully!\n");
}

void displayStudents() //function definition for displaying students
{
    FILE *fp;
    struct Student s;

    fp = fopen("students.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n----- STUDENT RECORDS -----\n");

    while (fscanf(fp, "%d|%49[^|]|%f",
                  &s.roll, s.name, &s.marks) == 3)
    {
        printf("\nRoll: %d", s.roll);
        printf("\nName: %s", s.name);
        printf("\nMarks: %.2f\n", s.marks);
    }

    fclose(fp);
}




int main()
{
    int choice;

    while (1)
    {
        printf("===== STUDENT MANAGEMENT =====\n\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Exit\n");

        printf("Enter choice: \n");
        if (scanf("%d", &choice) != 1)
            break;

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

