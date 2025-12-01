#include<iostream>
#define dot main
using namespace std;
__declspec(dllimport)double add(double a,double b);
__declspec(dllimport)double subtract(double a,double b);
__declspec(dllimport)double multiply(double a,double b);
__declspec(dllimport)double divide(double a,double b);
int dot(){
    double a,b,n;
    char s;
    bool t;
    t=true;
    while(t){
        cout<<"输入两个数字，用空格分隔:";
        cin>>a>>b;
        cout<<"输入一个字符"<<endl<<"+ - * / !(退出程序)"<<endl;
        cin>>s;
        switch(s){
            case '+':
                n=add(a,b);
                cout<<n<<endl;
                break;
            case '-':
                n=subtract(a,b);
                cout<<n<<endl;
                break;
            case '*':
                n=multiply(a,b);
                cout<<n<<endl;
                break;
            case '/':
                n=divide(a,b);
                cout<<n<<endl;
                break;
            case '!':
                t=false;
                break;
            default:
                cout<<"无效的输入"<<endl;
        }
    }
}