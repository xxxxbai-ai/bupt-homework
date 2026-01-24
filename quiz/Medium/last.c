/**
 * Write a program to simulate user registration.
 *  At the beginning of the program, generate a random integer from 1 to 3 to represent the registration type:
 *  1 for username registration, 
 * 2 for phone number registration, 
 * and 3 for serial number registration. 
 * Depending on the registration type, prompt the user to enter information and then determine whether it meets the requirements: 
 * the username is a string with no more than 10 characters, the phone number is a 11-digit integer with the first two digits as 13, and the serial number is a 4-digit hexadecimal integer that must start with the hexadecimal digit A . 
 * If it passes the judgment, output "Registration Successful", otherwise output "Registration Failed".
 *  The judgment of the registration type requires the use of switch statements.
Be aware: On Windows x64 (e.g. Windows11), long int occupies 4 bytes, long long int occupies 8 bytes. While on modern MacOS (e.g. Sonoma) and Linux (e.g. Ubuntu 24.04) , both long int and long long int occupy 8 bytes.
编写一个模拟用户注册的程序。
程序开始时，生成一个1到3之间的随机整数，代表注册类型：1为用户名注册，2为手机号注册，3为序列号注册。
根据注册类型提示用户输入相应信息，并判断是否符合要求：
用户名为不超过10个字符的字符串，手机号为前两位是13的11位整数，
序列号为必须以十六进制数字A开头的4位十六进制整数。若通过判断则输出“注册成功”，否则输出“注册失败”
注册类型的判断要求使用switch语句。

注意：在Windows x64系统（如Windows11）上，long int占4字节，long long int占8字节；而在现代MacOS（如Sonoma）和Linux系统（如Ubuntu 24.04）上，long int和long long int均占8字节。
 */

/**
 * @file last.c
 * @brief 用户注册模拟程序
 * 
 * 该程序模拟用户注册过程，根据随机生成的注册类型验证用户输入的信息是否符合要求。
 * 支持用户名注册、手机号注册和序列号注册三种方式。
 */
#include<stdio.h>
#include<time.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

/**
 * @brief 主函数，程序入口点
 * 
 * 生成随机注册类型，根据不同类型验证用户输入信息。
 * 
 * @return 0表示正常退出
 */

int main(){
    srand (time(NULL));///播种种子
    while(1)
    {
        int randomNumber = rand() % 3 + 1;///生成1-3的随机数
        printf("The registration type is %d\n", randomNumber);
        printf("Please register correctly according to the prompts.\n");    
        switch (randomNumber)
        {
            case 1:{
                printf("Username registration.\n");///数字1——用户名注册
                printf("Please enter a username"
                       "(a string with no more than 10 characters):\n");
                char username[11];///用户名不能超过10个字符
                fgets(username, sizeof(username), stdin);
                username[strcspn(username, "\n")] = '\0';

                /// 验证用户名长度是否符合标准
                if (strlen(username) > 0 && strlen(username) <= 10)
                {
                    printf("Registration Successful.\n");
                }else
                {
                    printf("Registration Failed.\n");
                    while (getchar() != '\n');
                }
                break;}
            case 2:{
                printf("Phone number registration.\n");
                printf("Enter an 11-digit mobile phone number"
                       "starting with '13':\n");
                char phoneNumber[12];
                fgets(phoneNumber, sizeof(phoneNumber), stdin);
                phoneNumber[strcspn(phoneNumber, "\n")] = '\0';

                int valid = 1;
                /// 验证手机号长度
                if (strlen(phoneNumber) != 11)
                {
                    valid = 0;
                }
                /// 验证前两位
                if (phoneNumber[0] != '1' || phoneNumber[1] != '3')
                {
                    valid = 0;
                }
                /// 验证后九位是否是数字
                if (valid)
                {
                    for (size_t i = 2; i < 11; i++)
                    {
                        if(!isdigit(phoneNumber[i]))
                        {
                            valid = 0;
                        }
                    }
                }
                if (valid)
                {
                    printf("Registration Successful.\n");
                }else
                {
                    printf("Registration Failed.\n");
                    while (getchar() != '\n');
                }

                break;}
            case 3:{
                printf("Serial number registration.\n"
                       "a 4-digit hexadecimal integer" 
                       "that must start with the hexadecimal digit A.\n");
                printf("Please enter the Serial number:\n");
                /// 存储用户输入的序列号
                char serial[100];
                /// 安全读取用户输入
                fgets(serial,sizeof(serial), stdin);
                /// 移除可能存在的换行符
                serial[strcspn(serial, "\n")] = '\0';

                /// 进行合法输入验证，0假1真
                int validSerial = 1;
                /// 验证序列号长度
                if (strlen(serial) != 4)
                {
                    validSerial = 0;
                }
                /// 验证首位是否为A
                if (validSerial)
                {
                    if (toupper(serial[0]) != 'A')
                    {
                        validSerial = 0;
                    }
                }
                ///验证后三位是否为十六进制数
                if (validSerial)
                {
                    for(size_t i = 1; i < 4; i++)
                    {
                        if (!isxdigit(serial[i]))
                        {
                            validSerial = 0;
                        }
                    }
                }

                if (validSerial)
                {
                    printf("Registration Successful.\n");
                }else
                {
                    printf("Registration Failed.\n");
                    while(getchar() != '\n');
                }
                break;}
            default:{
                printf("Registration Failed.\n");
                break;}
        }
    
        printf("Do you want to continue? (y/n):\n ");
        char choice;
        scanf(" %c", &choice);
        while (getchar() != '\n'); /// 清除输入缓冲区
        
        if (choice == 'n' || choice == 'N')
        {
            break;
        }  
    }       
    printf("\n");

    return 0;/// 程序正常退出
}