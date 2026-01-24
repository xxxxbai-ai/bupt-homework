#include<stdio.h>
#include<string.h>

typedef enum Grade{
    A,///4.0
    B,///3.0
    C,///2.0
    D,///1.0
    F///0.0
}Grade;

typedef struct Student
{
    char name[50];
    unsigned int id;
    Grade grade[5]
}Student;
/// 转化GPA为具体的数值
float gradetoGPA(Grade grade)
{
    switch (grade)
    {
    case A:
        return 4.0;
    case B:
        return 3.0;
    case C:
        return 2.0;
    case D:
        return 1.0;
    case F:
        return 0.0;
    default:
        printf("Invalid input!!!!");
        break;
    }
}
void addStudents(Student *s)
{
    printf("请输入学生姓名:");
    while (getchar () != '\n');/// 清除缓冲区
    fgets(s->name, sizeof(s->name), stdin);
    s->name[strcspn(s->name,"\n")] = '\0';/// 删去可能存在的换行符

    printf("请输入学生学号:");
    scanf("%u", &s->id);

    for (int i = 0; i < 5; i++)
    {
        printf("请输入第%d门的成绩(A、B、C、D、F):\n", i + 1);
        char gradeInput;
        while(getchar() != '\n');
        scanf("%c", &gradeInput);

        switch (gradeInput)
        {
        case 'A':
            s->grade[i] = A;
            break;
        case 'B':
            s->grade[i] = B;
            break;
        case 'C':
            s->grade[i] = C;
            break;
        case 'D':
            s->grade[i] = D;
            break;
        case 'F':
            s->grade[i] = F;
            break;
        default:
            printf("Invalid input!!!!");
            i--;
            continue;
        }

    }

};
float GPA(Student s)
{
    float totalGPA = 0.0;
    for (int i = 0; i < 5; i++)
    {
        totalGPA += gradetoGPA(s.grade[i]);
    }
    /// calculate the GPA
    return totalGPA / 5;
};
float classAverGPA(int studentsNum, Student student[]){
    float totalSum = 0;

    for (int i = 0; i < studentsNum; i++)
    {
        totalSum += GPA(student[i]);
    }

    printf("班级平均GPA是:%f", totalSum / studentsNum);
    return totalSum / studentsNum;
};

int main(){
    char choice;
    int studentsNum;
    printf("请输入班级人数:\n");
    scanf("%d", &studentsNum);
    Student student[studentsNum];
    printf("是否添加学生:(y/n)\n");
    scanf(" %c", &choice);
    for (int i = 0;i < studentsNum; i++)
    {
        if (choice == 'y')
        {
            addStudents(&student[i]);
        }
    }

    for (int i = 0; i < studentsNum; i++){
    printf("学生姓名:%s\n", student[i].name);
    printf("学生学号:%u\n", student[i].id);
    printf("学生的GPA:%f\n", GPA(student[i]));
    }
    classAverGPA(studentsNum, student);

    return 0;
}