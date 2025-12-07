#include <windows.h>
#include <string>
#include <fstream>
#include <vector>
#include <commdlg.h>
#include <uxtheme.h>

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "uxtheme.lib")

// 全局变量
HWND hEditHex, hEditText, hBtnOpen, hBtnSave;
HINSTANCE hInst;

// 函数声明
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void SyncScroll(HWND hEditFrom, HWND hEditTo);
void UpdateHexContent(const char* text);
void UpdateTextContent(const char* hex);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    hInst = hInstance;
    FreeConsole();
    // 注册窗口类
    WNDCLASSEX wcex;
    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
    wcex.lpfnWndProc = WindowProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = (HICON)LoadImage(NULL, "icon.ico", IMAGE_ICON, 0, 0, LR_LOADFROMFILE);
    wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = NULL;
    wcex.lpszClassName = "HexEditorClass";
    wcex.hIconSm = (HICON)LoadImage(NULL, "icon.ico", IMAGE_ICON, 0, 0, LR_LOADFROMFILE);

    if (!RegisterClassEx(&wcex)) {
        return 1;
    }

    // 创建主窗口并应用主题
    // 创建主窗口
    HWND hwnd = CreateWindowExA(0, "HexEditorClass", "Oak-16 Hex Editor_v 1.0.0.1", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 800, 600, NULL, NULL, hInstance, NULL);

    // 设置窗口主题
    SetWindowTheme(hwnd, L"Explorer", NULL);

    if (!hwnd) {
        return 1;
    }

    // 添加最小尺寸限制
    MINMAXINFO mmi;
    mmi.ptMinTrackSize.x = 800; // 最小宽度
    mmi.ptMinTrackSize.y = 600; // 最小高度
    SendMessage(hwnd, WM_GETMINMAXINFO, (WPARAM)&mmi, (LPARAM)&mmi);

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    // 消息循环
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}

// 窗口过程函数
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            // 创建十六进制显示编辑框
            hEditHex = CreateWindowExA(
                0,
                "EDIT",
                "",
                WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE | ES_AUTOHSCROLL | WS_VSCROLL | ES_READONLY,
                10, 10, 380, 400,
                hwnd, (HMENU)100, hInst, NULL);

            // 创建文本显示编辑框
            hEditText = CreateWindowExA(
                0,
                "EDIT",
                "",
                WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE | WS_VSCROLL | ES_AUTOHSCROLL | ES_READONLY,
                400, 10, 380, 400,
                hwnd, (HMENU)101, hInst, NULL);

            // 创建按钮
            hBtnOpen = CreateWindowExA(
                0,
                "BUTTON",
                "打开文件",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                10, 420, 80, 30,
                hwnd, (HMENU)200, hInst, NULL);

            hBtnSave = CreateWindowExA(
                0,
                "BUTTON",
                "保存文件",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                100, 420, 80, 30,
                hwnd, (HMENU)201, hInst, NULL);

            // 设置字体
            HFONT hFont = CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, "Courier New");
            SendMessage(hEditHex, WM_SETFONT, (WPARAM)hFont, TRUE);
            SendMessage(hEditText, WM_SETFONT, (WPARAM)hFont, TRUE);
            break;
        }

        case WM_SIZE: {
            // 调整控件大小
            int width = LOWORD(lParam);
            int height = HIWORD(lParam);
            
            SetWindowPos(hEditHex, NULL, 10, 10, (width - 40) / 2, height - 100, SWP_NOZORDER);
            SetWindowPos(hEditText, NULL, (width - 40) / 2 + 20, 10, (width - 40) / 2, height - 100, SWP_NOZORDER);
            SetWindowPos(hBtnOpen, NULL, 10, height - 80, 80, 30, SWP_NOZORDER);
            SetWindowPos(hBtnSave, NULL, 100, height - 80, 80, 30, SWP_NOZORDER);
            break;
        }

        case WM_COMMAND: {
            int wmId = LOWORD(wParam);
            switch (wmId) {
                case 200: // 打开文件按钮
                    {
                        OPENFILENAMEA ofn;
                        char szFile[260] = {0};
                        
                        ZeroMemory(&ofn, sizeof(ofn));
                        ofn.lStructSize = sizeof(ofn);
                        ofn.hwndOwner = hwnd;
                        ofn.lpstrFile = szFile;
                        ofn.nMaxFile = sizeof(szFile);
                        ofn.lpstrFilter = "All Files\0*.*\0Text Files\0*.txt\0";
                        ofn.nFilterIndex = 1;
                        ofn.lpstrFileTitle = NULL;
                        ofn.nMaxFileTitle = 0;
                        ofn.lpstrInitialDir = NULL;
                        ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
                        
                        if (GetOpenFileNameA(&ofn)) {
                            HANDLE hFile = CreateFileA(szFile, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
                            if (hFile != INVALID_HANDLE_VALUE) {
                                DWORD fileSize = GetFileSize(hFile, NULL);
                                if (fileSize != INVALID_FILE_SIZE && fileSize < 1000000) { // 限制文件大小
                                    char* buffer = (char*)malloc(fileSize + 1);
                                    DWORD bytesRead;
                                    if (ReadFile(hFile, buffer, fileSize, &bytesRead, NULL)) {
                                        buffer[fileSize] = '\0';
                                        UpdateHexContent(buffer);
                                        UpdateTextContent(buffer);
                                    }
                                    free(buffer);
                                    CloseHandle(hFile);
                                }
                            }
                        }
                    }
                    break;
                    
                case 201: // 保存文件按钮
                    {
                        OPENFILENAMEA ofn;
                        char szFile[260] = {0};
                        
                        ZeroMemory(&ofn, sizeof(ofn));
                        ofn.lStructSize = sizeof(ofn);
                        ofn.hwndOwner = hwnd;
                        ofn.lpstrFile = szFile;
                        ofn.nMaxFile = sizeof(szFile);
                        ofn.lpstrFilter = "All Files\0*.*\0Text Files\0*.txt\0";
                        ofn.nFilterIndex = 1;
                        ofn.lpstrFileTitle = NULL;
                        ofn.nMaxFileTitle = 0;
                        ofn.lpstrInitialDir = NULL;
                        ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;
                        
                        if (GetSaveFileNameA(&ofn)) {
                            int textLen = GetWindowTextLengthA(hEditText);
                            if (textLen > 0) {
                                char* text = (char*)malloc(textLen + 1);
                                GetWindowTextA(hEditText, text, textLen + 1);
                                
                                HANDLE hFile = CreateFileA(szFile, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
                                if (hFile != INVALID_HANDLE_VALUE) {
                                    DWORD bytesWritten;
                                    WriteFile(hFile, text, textLen, &bytesWritten, NULL);
                                    CloseHandle(hFile);
                                }
                                free(text);
                            }
                        }
                    }
                    break;
            }
            break;
        }

        case WM_VSCROLL: {
            // 同步滚动条
            SyncScroll(hEditHex, hEditText);
            SyncScroll(hEditText, hEditHex);
            break;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

// 同步滚动条函数
void SyncScroll(HWND hEditFrom, HWND hEditTo) {
    SCROLLINFO siFrom, siTo;
    siFrom.cbSize = sizeof(siFrom);
    siFrom.fMask = SIF_ALL;
    GetScrollInfo(hEditFrom, SB_VERT, &siFrom);

    siTo.cbSize = sizeof(siTo);
    siTo.fMask = SIF_ALL;
    siTo.nMin = siFrom.nMin;
    siTo.nMax = siFrom.nMax;
    siTo.nPage = siFrom.nPage;
    siTo.nPos = siFrom.nPos;
    SetScrollInfo(hEditTo, SB_VERT, &siTo, TRUE);
}

// 更新十六进制内容
void UpdateHexContent(const char* text) {
    int len = strlen(text);
    char* hexBuffer = (char*)malloc(len * 4 + 1); // 每字节最多4字符（2十六进制+1空格+1换行符）
    char* ptr = hexBuffer;
    
    for (int i = 0; i < len; i++) {
        // 每15个字节添加一个换行符
        if (i > 0 && (i % 15) == 0) {
            strcpy(ptr, "\r\n");
            ptr += 2;
        }
        
        sprintf(ptr, "%02X ", (unsigned char)text[i]);
        ptr += 3;
    }
    *ptr = '\0';
    
    SetWindowTextA(hEditHex, hexBuffer);
    free(hexBuffer);
}

// 更新文本内容
void UpdateTextContent(const char* hex) {
    // 简单实现：直接显示原始文本
    SetWindowTextA(hEditText, hex);
}
