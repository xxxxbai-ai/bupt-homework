#include<stdio.h>
int main(){
    int NElements;

    size_t sumbytes = NElements * sizeof(double);

    printf("总字节数是%zu", sumbytes);
    return 0;
}