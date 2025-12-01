#include<iostream>
#include<windows.h>
#include<string>
#include"wubentu.h"
#define wubentu main
using namespace std;
int wubentu(){
	system("color 9f");
	system("title booting");
	cout<<"1) using normol mode"<<endl<<"2) using safe mode\n";
	cout<<"3) using iternter safe mode"<<endl<<"4) using debug mode\n";
	cout<<"5) Enable startup logging"<<endl<<"6) Disable driver enforced signatures\n";
	cout<<"7) Disable pre-start anti-malware protection"<<endl<<"8) Restart after disabling fails\n";
	string cmd,c1,c2;
	int mod;
	cin>>mod;
	W_BOOT(mod);
	system("title start");
	W_START();
	system("color 0F");
	while(true){
		cout<<"-$ ";
		cin>>cmd;
		if(cmd=="exit"||cmd=="quit"||cmd=="Q"){
			break;
		}
		W_CMD(cmd);
	}
}
