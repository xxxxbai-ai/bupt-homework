#include<stdio.h>
float compareMax(float x, float y){
    return(x>y)?x:y;
}
float compareMin(float x ,float y){
    return(x<y)?x:y;
}

int main(){
    float a , b , c , d , e;
    printf("分别输入五个数a,b,c,d,e:(以空格隔开)");
    scanf("%f %f %f %f %f",&a,&b,&c,&d,&e);

    float max = compareMax(a,b);
    max = compareMax(max,c);
    max = compareMax(max,d);
    max = compareMax(max,e);

    float min = compareMin(a,b);
    min = compareMin(min,c);
    min = compareMin(min,d);
    min = compareMin(min,e);

    printf("最大值是:%f\n",max);
    printf("最小值是:%f\n",min);

    return 0;
}