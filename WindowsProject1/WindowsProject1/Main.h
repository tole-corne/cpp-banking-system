
#ifndef WINDOWSPROJECT1_H
#define WINDOWSPROJECT1_H

#include "framework.h"
#include "WindowsProject1.h"
#include "SavingAccount.h"
#include "CurrentAccount.h"

#define MAX_LOADSTRING 100
#define BTN_LOGIN 101
#define BTN_SIGNUP 102
#define BTN_CREATE_ACCOUNT 103
#define EDIT_ACCOUNT_NUMBER 104
#define EDIT_PIN 105
#define STATIC_INFO 106

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

// Controls
HWND hAccountNumberEdit, hPinEdit, hCreateAccountButton, hInfoLabel, hLoginButton, hSignupButton;

// Function Prototypes
ATOM MyRegisterClass(HINSTANCE hInstance);
BOOL InitInstance(HINSTANCE, int);
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

void CreateInitialScreen(HWND hWnd) {
    hLoginButton = CreateWindowW(L"BUTTON", L"Login Account", WS_VISIBLE | WS_CHILD,
        150, 100, 150, 30, hWnd, (HMENU)BTN_LOGIN, hInst, nullptr);

    hSignupButton = CreateWindowW(L"BUTTON", L"Signup Account", WS_VISIBLE | WS_CHILD,
        150, 150, 150, 30, hWnd, (HMENU)BTN_SIGNUP, hInst, nullptr);
}

void CreateAccountControls(HWND hWnd) {
    ShowWindow(hLoginButton, SW_HIDE);
    ShowWindow(hSignupButton, SW_HIDE);

    hInfoLabel = CreateWindowW(L"STATIC", L"Account Type: Savings", WS_VISIBLE | WS_CHILD,
        50, 20, 300, 20, hWnd, (HMENU)STATIC_INFO, hInst, nullptr);

    CreateWindowW(L"STATIC", L"Enter Account Number:", WS_VISIBLE | WS_CHILD,
        50, 50, 150, 20, hWnd, nullptr, hInst, nullptr);

    hAccountNumberEdit = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER,
        200, 50, 200, 20, hWnd, (HMENU)EDIT_ACCOUNT_NUMBER, hInst, nullptr);

    CreateWindowW(L"STATIC", L"Set PIN:", WS_VISIBLE | WS_CHILD,
        50, 100, 150, 20, hWnd, nullptr, hInst, nullptr);

    hPinEdit = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_PASSWORD,
        200, 100, 200, 20, hWnd, (HMENU)EDIT_PIN, hInst, nullptr);

    hCreateAccountButton = CreateWindowW(L"BUTTON", L"Create Account", WS_VISIBLE | WS_CHILD,
        150, 150, 150, 30, hWnd, (HMENU)BTN_CREATE_ACCOUNT, hInst, nullptr);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        CreateInitialScreen(hWnd);
        break;

    case WM_COMMAND: {
        int wmId = LOWORD(wParam);

        switch (wmId) {
        case BTN_SIGNUP:
            CreateAccountControls(hWnd);
            break;

        case BTN_CREATE_ACCOUNT: {
            WCHAR accountNumber[50];
            WCHAR pin[10];

            GetWindowTextW(hAccountNumberEdit, accountNumber, 50);
            GetWindowTextW(hPinEdit, pin, 10);

            if (wcslen(accountNumber) == 0 || wcslen(pin) == 0) {
                MessageBox(hWnd, L"Please fill in all fields.", L"Error", MB_OK | MB_ICONERROR);
            }
            else {
                SavingAccount newAccount(accountNumber, pin);
                newAccount.saveToFile();
                MessageBox(hWnd, L"Account Created Successfully!", L"Success", MB_OK | MB_ICONINFORMATION);
            }
            break;
        }

        case BTN_LOGIN:
            MessageBox(hWnd, L"Login functionality coming soon.", L"Info", MB_OK | MB_ICONINFORMATION);
            break;

        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

ATOM MyRegisterClass(HINSTANCE hInstance) {
    WNDCLASSEXW wcex = { sizeof(WNDCLASSEX) };
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_WINDOWSPROJECT1));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszClassName = szWindowClass;
    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow) {
    hInst = hInstance;

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd) {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int nCmdShow) {
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_WINDOWSPROJECT1, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    if (!InitInstance(hInstance, nCmdShow)) {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_WINDOWSPROJECT1));
    MSG msg;

    while (GetMessage(&msg, nullptr, 0, 0)) {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int)msg.wParam;
}
#endif // WINDOWSPROJECT1_H
