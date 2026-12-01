#include <stdio.h>
#include <string.h>

struct Student
{
    int roll;
        char name[50];
    int marks[5];
    int total;
    float percentage;
    char grade;
};

void addStudent()
{
    struct Student s;
    int i;

    FILE *fp;

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll);

    printf("Enter Student Name: ");
    scanf(" %[^\n]", s.name);

    s.total = 0;

    printf("\nEnter marks in 5 subjects:\n");

    for(i = 0; i < 5; i++)
    {
        printf("Subject %d: ", i + 1);
        scanf("%d", &s.marks[i]);

        s.total += s.marks[i];
    }

    s.percentage = s.total / 5.0;

    if(s.percentage >= 90)
        s.grade = 'A';
    else if(s.percentage >= 75)
        s.grade = 'B';
    else if(s.percentage >= 60)
        s.grade = 'C';
    else if(s.percentage >= 40)
        s.grade = 'D';
    else
        s.grade = 'F';

    fp = fopen("students.txt", "a");

    if(fp == NULL)
    {
        printf("File cannot be opened!\n");
        return;
    }

    fprintf(fp, "%d %s ", s.roll, s.name);

    for(i = 0; i < 5; i++)
    {
        fprintf(fp, "%d ", s.marks[i]);
    }

    fprintf(fp, "%d %.2f %c\n",
            s.total, s.percentage, s.grade);

    fclose(fp);

    printf("\nStudent Record Saved Successfully!\n");
}

void displayStudents()
{
    struct Student s;
    int i;

    FILE *fp;

    fp = fopen("students.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    printf("\n------ STUDENT RESULTS ------\n");

    while(fscanf(fp, "%d %49s", &s.roll, s.name) == 2)
    {
        s.total = 0;

        for(i = 0; i < 5; i++)
        {
            fscanf(fp, "%d", &s.marks[i]);
        }

        fscanf(fp, "%d %f %c",
               &s.total, &s.percentage, &s.grade);

        printf("\nRoll Number: %d", s.roll);
        printf("\nName: %s", s.name);

        printf("\nMarks: ");

        for(i = 0; i < 5; i++)
        {
            printf("%d ", s.marks[i]);
        }

        printf("\nTotal: %d", s.total);
        printf("\nPercentage: %.2f%%", s.percentage);
        printf("\nGrade: %c\n", s.grade);
        printf("----------------------------\n");
    }

    fclose(fp);
}
void searchStudent()
{
    struct Student s;
    int roll, i, found = 0;

    FILE *fp;
    printf("\nEnter Roll Number to Search: ");
    scanf("%d", &roll);
    fp = fopen("students.txt", "r");

    if(fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    while(fscanf(fp, "%d %49s", &s.roll, s.name) == 2)
    {
        for(i = 0; i < 5; i++)
            fscanf(fp, "%d", &s.marks[i]);

        fscanf(fp, "%d %f %c",
               &s.total, &s.percentage, &s.grade);

        if(s.roll == roll)
        {
            found = 1;

            printf("\nStudent Found!");
            printf("\nName: %s", s.name);
            printf("\nTotal Marks: %d", s.total);
            printf("\nPercentage: %.2f%%", s.percentage);
            printf("\nGrade: %c\n", s.grade);
            break;
        }
    }

    if(found == 0)
        printf("\nStudent Not Found!\n");

    fclose(fp);
}

int main()
{
    int choice;

    do
    {
        printf("\n===== STUDENT RESULTS MANAGEMENT =====");
        printf("\n1. Add Student Result");
        printf("\n2. Display All Results");
        printf("\n3. Search Student Result");
        printf("\n4. Exit");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                printf("\nThank You!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while(choice != 4);

    return 0;
}