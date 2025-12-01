//使用CMake构建终端
/*
功能:
---1.
*/
#include"link.hpp"
class nb{
    public:bool TYPE=false;
    public:void SetColor(int ForgC,int BackC){
        WORD wColor=((BackC&0x0f)<<4)+(ForgC&0x0f);
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),wColor);
    }
    public:string GetUsername(){
        char username[256];
        DWORD size=sizeof(username);
        if(GetUserNameA(username,&size)){
            return string(username);
        }else{
            return"UNKNOW";
        }
    }
};
char computername[256];
DWORD size=sizeof(computername);
int main(int argc,char* argv[2]){
    if(argc>2){
        cout<<"参数不能大于1个!";
        return 1;
    }
    else if(argv[1]==" -v"||argv[1]==" -version"){
        cout<<"VERSION_INFO:3.2.2";
    }
    else if(argv[1]=="-h"||argv[1]=="-help"){
        cout<<"<HELP>"<<endl<<"- Q;quit;exit=退出"<<endl<<"</HELP>";
    }
    else if(argv[1]=="-API"){
        cout<<"WINAPI";
    }
    else{
        string input;
        nb config;
        config.SetColor(14,8);
        cout<<"code md:VERSION 3.2.2"<<endl<<"https://www.bilibili.com"<<endl;
        bool flag=true;
        while(flag){
            Sleep(1);
            //real code
            config.SetColor(2,8);
            cout<<config.GetUsername()<<"@"<<GetComputerNameA(computername,&size)<<" ";
            config.SetColor(5,8);
            cout<<"TYPE32 ";
            config.SetColor(6,8);
            cout<<"$DESKTOP"<<endl;
            config.SetColor(15,8);
            cout<<"$ ";
            getline(cin,input);
            if(input=="exit"||input=="quit"||input=="Q"){
                flag=false;
            }else if(input=="API"){
                cout<<"API:WINAPI"<<endl;
            }else{
                if(input==""){
                    continue;
                }
                cout<<"没有\'"<<input<<"\'命令."<<endl;
            }
        }
    }
    return 0;
}