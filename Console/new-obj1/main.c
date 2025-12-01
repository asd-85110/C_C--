#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<stdio.h>
#include<windows.h>
__declspec(dllimport)void booting(short mode);

int keys[10]={},in_keys[10];
int tmp;


int main(){
    system("title 启动");
    srand((unsigned int)time(NULL));
    for(int i=0;i<10;i++){
        keys[i]=rand()%9000+1000;
        tmp=i+1;
        printf("第%d个临时密钥%d\n",tmp,keys[i]);
    }
    for(int i=0;i<10;i++){
        tmp=i+1;
        printf("输入第%d个临时密钥:",tmp);
        scanf("%d",&in_keys[i]);
    }
    for(int i=0;i<10;i++){
        tmp=i+1;
        if(keys[i]==in_keys[i]){
            printf("第%d个密钥校验完成!\n",tmp);
        }
        else{
            printf("第%d个密钥输入错误!\n",tmp);
            break;
        }
    }
    system("pause");
}