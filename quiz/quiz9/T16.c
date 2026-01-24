/**
 * 16.Write a program to read 2 students’ information
 * (including string name, int age and bool gender)
 * input by the user and save the information into a file “Students.dat”
 * in binary mode.
 * You should construct a “Student” struct data type in your program
 * and save each student’s information just as a binary form struct.
 */

#include <stdio.h>
#include <stdbool.h>
typedef struct Student
{
    char name[100];
    int age;
    bool gender;
} Student;

int main()
{
    Student students[2];
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    for (int i = 0; i < 2; i++)
    {
        printf("Please enter the sutdent's name:\n");
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")] = '\0';

        printf("Please enter the student's age:\n");
        scanf("%d", &students[i].age);

        printf("Please enter the student's gender:\n");
        int gender;
        scanf("%d", &gender);
        students[i].gender = (gender == 1);

        while (getchar() != '\n')
            ;
    }
    FILE *file = fopen("Students.dat", "wb");
    if (file == NULL)
    {
        printf("Unable to open the file.\n");
        return 1;
    }
    size_t written = fwrite(students, sizeof(Student), 2, file);
    if (written == 2)
    {
        printf("\nSuccessfully save the information to 'Students.dat'\n");
    }
    else
    {
        printf("\nError.You don't save 2 students' information.\n", written);
    }
    fclose(file);
    return 0;
}
