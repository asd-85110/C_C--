#include<iostream>
#include<string>
#include<stdlib.h>
#ifdef _WIN32
    #include <io.h>
    #define ACCESS_FUNC _access
#else
    #include <unistd.h>
    #define ACCESS_FUNC access
#endif
using std::cout;
using std::endl;
using std::cin;
using std::string;
int main(int argc,char* argv[]){
    // 检查参数数量
    if (argc != 2) {
        cout << "用法: " << argv[0] << " <文件路径>" << endl;
        return 1;
    }

    string filePath = argv[1];
    
    // 使用access函数检查文件是否存在（mode=0）
    if (ACCESS_FUNC(filePath.c_str(), 0) == 0) {
        cout << "文件存在，正在执行..." << endl;
        
        // 构建执行命令
        string command;
        #ifdef _WIN32
            command = "\"" + filePath + "\"";
        #else
            command = "\"" + filePath + "\"";
        #endif
        
        // 执行文件
        int result = system(command.c_str());
        if (result != 0) {
            cout << "文件执行失败，返回代码: " << result << endl;
        }
    } else {
        cout << "不存在此文件: " << filePath << endl;
        return 1;
    }
    
    return 0;
}