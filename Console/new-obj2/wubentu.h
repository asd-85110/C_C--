#include<iostream>
#include<windows.h>
#include <string>
using namespace std;
#ifndef wubentu
void W_BOOT(int mod);
void W_BOOT(int mod){
	Sleep(30);
	switch(mod){
		case 1:
			cout<<"using normol mode";
			Sleep(390);
			break;
		case 2:
			cout<<"using safe mode";
			Sleep(390);
			break;
		case 3:
			cout<<"using iternter safe mode";
			Sleep(390);
			break;
		case 4:
			cout<<"using debug mode";
			Sleep(390);
			break;
		case 5:
			cout<<"enable startup logging";
			Sleep(390);
			break;
		case 6:
			cout<<"disable driver enforced signatures";
			Sleep(390);
			break;
		case 7:
			cout<<"Disable pre-start anti-malware protection";
			Sleep(390);
			break;
		case 8:
			cout<<"Restart after disabling fails";
			Sleep(390);
			break;
		default:
			cout<<"start fail";
			Sleep(200);
	}
	cout<<endl;
	system("color 4f");
	for(int i=0;i<30;i++){
		cout<<"booting."<<endl;
		Sleep(80);
		system("cls");
		cout<<"booting.."<<endl;
		Sleep(80);
		system("cls");
		cout<<"booting..."<<endl;
		Sleep(80);
		system("cls");
	}
}
void W_START();
void W_START(){
	Sleep(200);
	for(int i=0;i<40;i++){
		cout<<"load files  [\\]";
		Sleep(40);
		system("cls");
		cout<<"load files  [|]";
		Sleep(40);
		system("cls");
		cout<<"load files  [/]";
		Sleep(40);
		system("cls");
		cout<<"load files  [-]";
		Sleep(40);
		system("cls");
	}
}
void W_CMD(string h);
void W_CMD(string h){}
#endif
