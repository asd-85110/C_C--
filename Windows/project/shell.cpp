#include<iostream>
#include<cstdlib>
using namespace std;
int main(int argc,char* argv[3]){
    if(argc>4){
        cout<<"参数不能大于3个!";
        return 1;
    }else{
        cout<<argv[1];
        if(argv[1]=="-v"||argv[1]=="-version"){
            cout<<"melon-version:1.0.1.2"<<endl<<"type=alpha"<<endl<<"alpha-make-time:2020/11/16-星期日";
        }else{
            if(argv[1]=="-read"){
                cout<<"using VScode or else to read 'README.md'";
                //*.obj is wrong
            }
            else if(argv[1]=="-dict=make"){
                for(int i=1;i<255;i++){
                    cout<<"config:"<<rand()<<endl;
                    cout<<"159753isinfo-"<<rand()<<endl;
                }
                cout<<"ERROR:None";
            }
        }
        return 0;
    }
}