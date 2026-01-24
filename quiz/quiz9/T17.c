#include <stdio.h>
#include <stdbool.h>
#include <string.h>

typedef struct Student
{
    char name[100];
    int age;
    bool gender;
} Student;

void insertRecord()
{
    Student newStudent;

    printf("Enter students' information:\n");

    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    printf("name: ");
    fgets(newStudent.name, 100, stdin);
    newStudent.name[strlen(newStudent.name) - 1] = '\0';

    printf("age: ");
    scanf("%d", &newStudent.age);

    printf("gender: ");
    int g;
    scanf("%d", &g);
    newStudent.gender = g;
    // 打开文件
    FILE *in = fopen("Students.dat", "rb");
    FILE *out = fopen("temp.dat", "wb");

    if (!in || !out)
    {
        printf("ERROR\n");
        return;
    }

    Student s;

    // 读取并写入第一个学生
    if (fread(&s, sizeof(Student), 1, in))
    {
        fwrite(&s, sizeof(Student), 1, out);          // 原第一个学生
        fwrite(&newStudent, sizeof(Student), 1, out); // 新学生

        // 写入剩余学生
        while (fread(&s, sizeof(Student), 1, in))
        {
            fwrite(&s, sizeof(Student), 1, out);
        }
    }

    fclose(in);
    fclose(out);

    // 替换文件
    remove("Students.dat");
    rename("temp.dat", "Students.dat");

    printf("新学生已插入到第一个学生之后\n");
}

int main()
{
    insertRecord();
    return 0;
}