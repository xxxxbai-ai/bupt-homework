/**
 * 18.Based on Quiz17,
 * write a function insertRecordSorted()
 *  which opens the file “Students.dat”
 * and insert a new Student record according to the sequence of the name.
 *  Hint: you need to read in all the students/student names from the file
 * and then find which position the new record should be insert into.

 */

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

typedef struct Student
{
    char name[100];
    int age;
    bool gender;
} Student;

void insertRecordSorted()
{
    Student students[100];
    int studentCount = 0;

    //  读取所有现有学生
    FILE *file = fopen("Students.dat", "rb");
    if (file != NULL)
    {
        while (fread(&students[studentCount], sizeof(Student), 1, file) == 1)
        {
            studentCount++;
            if (studentCount >= 100)
                break;
        }
        fclose(file);
    }

    //  获取新学生信息
    Student newStudent;

    printf("输入新学生信息（按姓名排序插入）:\n");

    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    printf("姓名: ");
    fgets(newStudent.name, 100, stdin);
    newStudent.name[strlen(newStudent.name) - 1] = '\0';

    printf("年龄: ");
    scanf("%d", &newStudent.age);

    printf("性别(1=男,0=女): ");
    int g;
    scanf("%d", &g);
    newStudent.gender = (g == 1);

    //  找到插入位置
    int pos = studentCount; // 默认插入到最后

    for (int i = 0; i < studentCount; i++)
    {
        if (strcmp(newStudent.name, students[i].name) < 0)
        {
            pos = i;
            break;
        }
    }

    // 插入新学生
    // 向后移动元素
    for (int i = studentCount; i > pos; i--)
    {
        students[i] = students[i - 1];
    }

    students[pos] = newStudent;
    studentCount++;

    //  写回文件
    file = fopen("Students.dat", "wb");
    if (file == NULL)
    {
        printf("无法写入文件\n");
        return;
    }

    fwrite(students, sizeof(Student), studentCount, file);
    fclose(file);

    printf("\n插入完成\n");
}

int main()
{
    insertRecordSorted();
    return 0;
}