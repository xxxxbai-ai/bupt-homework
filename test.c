// #include <stdio.h>
// int main(){
//     int N,i=1;
//     printf("请输入一个正整数N:");
//     scanf("%d",&N);
//     for(int i=1;i<=N;i++){
//         for(int j=1;j<=i;j++){
//             int project=i*j;
//             printf("%d*%d=%d\t",i,j,project);
//         }
//         printf("\n");
//     }
//     return 0;

// }



// #include <stdio.h>
// int main(){
//     int N,i=1;
//     printf("请输入一个正整数N:");
//     scanf("%d",&N);
//     while(i<=N){
//         int j=1;
//         while(j<=i){
//             int product=i*j;
//             printf("%d*%d=%d\t",i,j,product);
//             j++;
//         }
//         printf("\n");
//         i++;

//     }

//     return 0;

// }


// #include <stdio.h>
// int main(){
//     int N,i=1;
//     printf("请输入一个正整数N:");
//     scanf("%d",&N);
//     do {
//         int j=1;
//         do {
//             int product=i*j;
//             printf("%d*%d=%d\t",i,j,product);
//             j++;
//         }
//         while(j<=i);
//         printf("\n");
//         i++;
//     }
//     while(i<=N);
//     return 0;
// }




// #include <stdio.h>
// int main(){
//     int N,i=1,total=0,result=1;
//     printf("请输入正整数N:");
//     scanf("%d",&N);
//     for(int i=1;i<=N;i++){
//         result=1;
//         for(int j=1;j<=i;j++){
//             result=result*j;
//         }
//             total=total+result;    

//     }
//     printf("从1到%d的阶乘和是%d",N,total);
//     return 0; 
// }






// #include <stdio.h>
// int main(){
//     int N,i=1,total=0,result=1;
//     printf("请输入正整数N:");
//     scanf("%d",&N);
//     while(i<=N){
//         int j=1;
//         int result=1;
//         while(j<=i){
//             result=result*j;
//             j++;

//         }
//         i++;
//         total=total+result;

//     }
//     printf("从1到%d的阶乘和是%d",N,total);
//     return 0; 
// }








#include <stdio.h>
int main(){
    int N,i=1,total=0,result=1;
    printf("请输入正整数N:");
    scanf("%d",&N);
    do{
        int j=1;
        int result=1;
        do{
            result=result*j;
            j++;
        }
        while(j<=i);
        total=total+result;
        i++;       
        printf("\n");
    }while(i<=N);
    
    printf("从1到%d的阶乘和是%d",N,total);
    return 0; 
}
//一定要注意i++,j++的位置，要记得重置result=1