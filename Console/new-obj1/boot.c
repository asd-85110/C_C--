#include<stdio.h>
#include<windows.h>
__declspec(dllexport)void booting(char mode){
    //以下为驱动代码
    switch (mode)
    {
    case 'n':
        printf("以普通模式启动：%c",mode);
        break;
    case 'd':
        printf("以调试模式启动：%c",mode);
        break;
    case '!':
        printf("以停止启动：%c",mode);
        break;
    default:
        printf("以&P模式停止启动:%c",mode);
        break;
    }
}