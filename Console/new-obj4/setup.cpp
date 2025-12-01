#include<iostream>
#include<windows.h>
#include<cstdlib>
#include<ctime>
using namespace std;
int main()
{
    system("title Visual Studio7086安装程序");
    srand((unsigned int)time(NULL));
    HWND hwnd=GetConsoleWindow();
    char install_command;
    float B=0.05;
    bool install_infomation[10];
    ShowWindow(hwnd,SW_HIDE);
    if(MessageBox(hwnd,"即将为您启动Visual Studio7086安装程序","Visual Studio7086 installer",MB_YESNO|MB_ICONQUESTION)==IDYES)
    {
        MessageBox(hwnd,"安装开始!","Visual Studio7086 installer",MB_OK|MB_ICONASTERISK);
        Beep(500,20);
        ShowWindow(hwnd,SW_SHOW);
        system("color 57");
        cout<<"欢迎使用Visual Studio7086"<<endl<<"配置信息：是否安装MSVC编译器？";
        cin>>install_command;
        if(install_command=='Y'||install_command=='y')
        {
            install_infomation[0]=true;
        }
        else
        {
            install_infomation[0]=false;
        }
        cout<<"配置信息：是否安装Python-IDE？";
        cin>>install_command;
        if(install_command=='Y'||install_command=='y')
        {
            install_infomation[1]=true;
            B+=2.05;
        }
        else
        {
            install_infomation[1]=false;
        }
        cout<<"配置信息：是否安装C/C++移动端开发-IDE？";
        cin>>install_command;
        if(install_command=='Y'||install_command=='y')
        {
            install_infomation[2]=true;
            B+=5.29;
        }
        else
        {
            install_infomation[2]=false;
        }
        cout<<"配置信息：是否安装C/C++固定端开发-IDE？";
        cin>>install_command;
        if(install_command=='Y'||install_command=='y')
        {
            install_infomation[3]=true;
            B+=4.26;
        }
        else
        {
            install_infomation[3]=false;
        }
        cout<<"配置信息：是否安装go-IDE？";
        cin>>install_command;
        if(install_command=='Y'||install_command=='y')
        {
            install_infomation[4]=true;
            B+=3.68;
        }
        else
        {
            install_infomation[4]=false;
        }
        cout<<"配置信息：是否安装C#-IDE？";
        cin>>install_command;
        if(install_command=='Y'||install_command=='y')
        {
            install_infomation[5]=true;
            B+=4.97;
        }
        else
        {
            install_infomation[5]=false;
        }
        cout<<"配置信息：是否安装HTML-5？";
        cin>>install_command;
        if(install_command=='Y'||install_command=='y')
        {
            install_infomation[6]=true;
            B+=0.85;
        }
        else
        {
            install_infomation[6]=false;
        }
        cout<<"配置信息：是否安装CSS-3？";
        cin>>install_command;
        if(install_command=='Y'||install_command=='y')
        {
            install_infomation[7]=true;
            B+=0.54;
        }
        else
        {
            install_infomation[7]=false;
        }
        cout<<"配置信息：是否安装JavaScript-7？";
        cin>>install_command;
        if(install_command=='Y'||install_command=='y')
        {
            install_infomation[8]=true;
            B+=1.02;
        }
        else
        {
            install_infomation[8]=false;
        }
        cout<<"配置信息：是否安装JAVA-IDE？";
        cin>>install_command;
        if(install_command=='Y'||install_command=='y')
        {
            install_infomation[9]=true;
            B+=3.25;
        }
        else
        {
            install_infomation[9]=false;
        }
        cout<<"安装所需:"<<B<<"MB,";
        system("pause");
        for(int i=1;i<=1550;i++)
        {
            cout<<"功能区"<<i<<"正在安装"<<endl;
            Sleep(30);
            cout<<"功能区"<<i<<"成功安装"<<endl;
            if(i%50==0)
            {
                Beep(280,50);
                Sleep(1000);
                MessageBox(hwnd,"模块安装完成!","Visual Studio7086 installer",MB_OK|MB_ICONASTERISK);
                cout<<"模块"<<i/50<<"安装完成！"<<endl;
            }
        }
        cout<<"安装完成后，请等待安装程序清理..."<<endl;
        Sleep(20000);
        cout<<"清理完成,";
        system("pause");
    }
    else
    {
        MessageBox(hwnd,"安装已取消!","Visual Studio7086 installer",MB_OK|MB_ICONASTERISK);
    }
}