#include <windows.h>

// 窗口过程函数声明
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// 按钮ID定义
#define ID_BEEP_BUTTON 1001
#define ID_MESSAGE_BUTTON 1002

// 全局变量
int g_minWidth = 725;
int g_minHeight = 525;
HICON g_hIcon = NULL;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   LPSTR lpCmdLine, int nCmdShow) {
                    FreeConsole();
    // 1. 加载图标
    g_hIcon = (HICON)LoadImage(NULL, "icon.ico", IMAGE_ICON, 0, 0, LR_LOADFROMFILE);
    if (!g_hIcon) {
        g_hIcon = LoadIcon(NULL, IDI_APPLICATION);
    }

    // 2. 注册窗口类
    WNDCLASS wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "MyWindowClass";
    wc.hIcon = g_hIcon;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);  // 设置背景色，避免变黑
    wc.style = CS_HREDRAW | CS_VREDRAW;  // 窗口大小改变时重绘
    
    if (!RegisterClass(&wc)) {
        MessageBox(NULL, "窗口类注册失败!", "错误", MB_ICONERROR);
        return 0;
    }

    // 3. 创建窗口
    HWND hwnd = CreateWindow(
        "MyWindowClass", 
        "title", 
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 
        CW_USEDEFAULT, 
        800, 
        600, 
        NULL, 
        NULL, 
        hInstance, 
        NULL
    );

    if (!hwnd) {
        MessageBox(NULL, "窗口创建失败!", "错误", MB_ICONERROR);
        return 0;
    }

    // 4. 创建按钮控件
    CreateWindow(
        "BUTTON", 
        "Beep", 
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        50, 50, 100, 30, 
        hwnd, 
        (HMENU)ID_BEEP_BUTTON,
        hInstance, 
        NULL
    );

    CreateWindow(
        "BUTTON", 
        "Message", 
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        200, 50, 100, 30, 
        hwnd, 
        (HMENU)ID_MESSAGE_BUTTON,
        hInstance, 
        NULL
    );

    // 5. 显示窗口
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    // 6. 消息循环
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    // 清理资源
    if (g_hIcon && g_hIcon != LoadIcon(NULL, IDI_APPLICATION)) {
        DestroyIcon(g_hIcon);
    }

    return msg.wParam;
}

// 窗口过程函数
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_COMMAND: {
            int wmId = LOWORD(wParam);
            // 处理按钮点击事件
            if (wmId == ID_BEEP_BUTTON) {
                Beep(255, 255);  // 发出蜂鸣声
            } else if (wmId == ID_MESSAGE_BUTTON) {
                MessageBox(hwnd, "a", "b", MB_OK);  // 弹出消息框
            }
            break;
        }
        
        case WM_GETMINMAXINFO: {
            // 设置窗口最小尺寸
            MINMAXINFO* mmi = (MINMAXINFO*)lParam;
            mmi->ptMinTrackSize.x = g_minWidth;
            mmi->ptMinTrackSize.y = g_minHeight;
            break;
        }
        
        case WM_SIZE: {
            // 窗口大小改变时调整控件布局
            int clientWidth = LOWORD(lParam);
            int clientHeight = HIWORD(lParam);
            
            // 调整按钮位置使其随窗口大小变化
            HWND beepButton = GetDlgItem(hwnd, ID_BEEP_BUTTON);
            HWND msgButton = GetDlgItem(hwnd, ID_MESSAGE_BUTTON);
            
            // 计算控件新位置（保持相对位置）
            SetWindowPos(beepButton, NULL, 
                        clientWidth/4 - 50, clientHeight/2 - 15,
                        100, 30, SWP_NOZORDER);
            
            SetWindowPos(msgButton, NULL, 
                        clientWidth*3/4 - 50, clientHeight/2 - 15,
                        100, 30, SWP_NOZORDER);
            
            // 强制重绘窗口，避免变黑
            InvalidateRect(hwnd, NULL, TRUE);
            UpdateWindow(hwnd);
            break;
        }
        
        case WM_ERASEBKGND: {
            // 处理背景擦除，避免闪烁和变黑
            HDC hdc = (HDC)wParam;
            RECT rect;
            GetClientRect(hwnd, &rect);
            
            // 使用窗口背景色填充
            HBRUSH hBrush = (HBRUSH)(COLOR_WINDOW + 1);
            FillRect(hdc, &rect, hBrush);
            return 1;  // 表示已处理背景擦除
        }
        
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            
            // 确保控件不被覆盖的重绘逻辑
            EndPaint(hwnd, &ps);
            break;
        }
        
        case WM_DESTROY: {
            PostQuitMessage(0);
            break;
        }
        
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}
