/**
 * 15.Write a program,
 *  Open a binary file “Numbers.dat” and write 10 double numbers to the file.
 * Then read back these numbers and print them out.
 */

#include <stdio.h>

int main()
{
    FILE *file = fopen("Numbers.dat", "wb");
    if (file == NULL)
    {
        printf("This file is unable to open:\n");
        return -1;
    }
    double number[10];
    printf("Please to enter 10 double numbers to the file:\n");
    for (int i = 0; i < 10; i++)
    {
        printf("Please enter the %d number:\n", i + 1);
        if (scanf("%lf", &number[i]) == 1)
        {
            continue;
        }
        else
        {
            printf("Please enter the double numbers.\n");
            fclose(file);
            return -1;
        }
    }
    size_t written = fwrite(number, sizeof(double), 10, file);
    if (written != 10)
    {
        printf("You dont enter enough numbers.\n");
    }
    else
    {
        printf("Successfully write.\n");
    }
    fclose(file);
    file = fopen("Numbers.dat", "rb");
    if (file == NULL)
    {
        printf("This file is not exist.\n");
        return -1;
    }
    double readNumber[10];
    size_t read = fread(readNumber, sizeof(double), 10, file);
    if (read != 10)
    {
        printf("Error!Can't read 10 numbers.\n");
    }
    else
    {
        printf("Successfully read.\n");
    }
    fclose(file);
    for (int i = 0; i < 10; i++)
    {
        printf("number%2d:%lf", i + 1, readNumber[i]);
    }
    return 0;
}