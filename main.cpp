#include <windows.h>
#include <string>

#define ID_BUTTON_ADD 1001
#define ID_EDIT_A     1002
#define ID_EDIT_B     1003
#define ID_LABEL_RESULT 1004

HWND hEditA, hEditB, hResult;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE: {
        // Label A
        CreateWindowW(L"STATIC", L"Number A:",
            WS_VISIBLE | WS_CHILD,
            20, 20, 80, 25, hwnd, NULL, NULL, NULL);

        // Input A
        hEditA = CreateWindowW(L"EDIT", L"",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER,
            110, 20, 150, 25, hwnd, (HMENU)ID_EDIT_A, NULL, NULL);

        // Label B
        CreateWindowW(L"STATIC", L"Number B:",
            WS_VISIBLE | WS_CHILD,
            20, 60, 80, 25, hwnd, NULL, NULL, NULL);

        // Input B
        hEditB = CreateWindowW(L"EDIT", L"",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER,
            110, 60, 150, 25, hwnd, (HMENU)ID_EDIT_B, NULL, NULL);

        // Add Button
        CreateWindowW(L"BUTTON", L"Add",
            WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
            110, 100, 150, 35, hwnd, (HMENU)ID_BUTTON_ADD, NULL, NULL);

        // Result Label
        hResult = CreateWindowW(L"STATIC", L"Result: ",
            WS_VISIBLE | WS_CHILD,
            20, 150, 250, 30, hwnd, (HMENU)ID_LABEL_RESULT, NULL, NULL);

        break;
    }
    case WM_COMMAND: {
        if (LOWORD(wParam) == ID_BUTTON_ADD) {
            wchar_t bufA[64], bufB[64];
            GetWindowTextW(hEditA, bufA, 64);
            GetWindowTextW(hEditB, bufB, 64);

            int a = _wtoi(bufA);
            int b = _wtoi(bufB);
            int sum = a + b;

            std::wstring result = L"Result: " + std::to_wstring(sum);
            SetWindowTextW(hResult, result.c_str());
        }
        break;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"MyGuiApp";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0, CLASS_NAME, L"Simple Calculator",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 310, 230,
        NULL, NULL, hInstance, NULL);

    if (!hwnd) return 0;

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
