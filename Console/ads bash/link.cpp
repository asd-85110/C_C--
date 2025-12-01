__declspec(dllexport)char bCall(char args[3]){
    char bResult[6]="Call ";
    for(short arg=0;arg<3;arg++){
        if(args[arg]=='d'){
            bResult[5]='D';
        }
    }
}