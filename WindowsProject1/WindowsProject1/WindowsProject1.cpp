#include "framework.h"
#include "WindowsProject1.h"
#include "SavingAccount.h"
#include "CurrentAccount.h"
#include <fstream>
#include "main_menu.h"

#include <windows.h>
#define MAX_LOADSTRING 100
#define BTN_LOGIN 101
#define BTN_SIGNUP 102
#define BTN_CREATE_ACCOUNT 103
#define BTN_LOGIN_ACTION 104
#define EDIT_ACCOUNT_NUMBER 105
#define EDIT_PIN 106
#define STATIC_INFO 107

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

// Controls
HWND hAccountNumberEdit, hPinEdit, hCreateAccountButton, hInfoLabel, hLoginButton, hSignupButton, hLoginActionButton;

// Function Prototypes
ATOM MyRegisterClass(HINSTANCE hInstance);
BOOL InitInstance(HINSTANCE, int);
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
bool verifyLogin(const std::wstring& accountNumber, const std::wstring& pin);
void CreateInitialScreen(HWND hWnd);
void CreateLoginControls(HWND hWnd);
void CreateSignUpControls(HWND hWnd);
void CreateAccountControls(HWND hWnd);
void CreateLoginActionButton(HWND hWnd) {
    hLoginActionButton = CreateWindowW(L"BUTTON", L"Login", WS_VISIBLE | WS_CHILD,
        150, 150, 150, 30, hWnd, (HMENU)BTN_LOGIN_ACTION, hInst, nullptr);
}

bool verifyLogin(const std::wstring& accountNumber, const std::wstring& pin) {
    std::wifstream file("accounts.txt");
    if (!file.is_open()) {
        MessageBox(nullptr, L"Failed to open the accounts file.", L"Error", MB_OK | MB_ICONERROR);
        return false;
    }

    std::wstring storedAccountNumber, storedPin, accountType;
    while (file >> storedAccountNumber >> storedPin >> accountType) {
        if (storedAccountNumber == accountNumber && storedPin == pin) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

void CreateInitialScreen(HWND hWnd) {
    hLoginButton = CreateWindowW(L"BUTTON", L"Login Account", WS_VISIBLE | WS_CHILD,
        150, 100, 150, 30, hWnd, (HMENU)BTN_LOGIN, hInst, nullptr);

    hSignupButton = CreateWindowW(L"BUTTON", L"Signup Account", WS_VISIBLE | WS_CHILD,
        150, 150, 150, 30, hWnd, (HMENU)BTN_SIGNUP, hInst, nullptr);
}

void CreateLoginControls(HWND hWnd) {
    ShowWindow(hSignupButton, SW_HIDE);
    ShowWindow(hLoginButton, SW_HIDE);

    CreateWindowW(L"STATIC", L"Enter Account Number:", WS_VISIBLE | WS_CHILD,
        50, 50, 150, 20, hWnd, nullptr, hInst, nullptr);

    hAccountNumberEdit = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER,
        200, 50, 200, 20, hWnd, (HMENU)EDIT_ACCOUNT_NUMBER, hInst, nullptr);

    CreateWindowW(L"STATIC", L"Enter PIN:", WS_VISIBLE | WS_CHILD,
        50, 100, 150, 20, hWnd, nullptr, hInst, nullptr);

    hPinEdit = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_PASSWORD,
        200, 100, 200, 20, hWnd, (HMENU)EDIT_PIN, hInst, nullptr);

    hLoginActionButton = CreateWindowW(L"BUTTON", L"Login", WS_VISIBLE | WS_CHILD,
        150, 150, 150, 30, hWnd, (HMENU)BTN_LOGIN_ACTION, hInst, nullptr);

    CreateWindowW(L"STATIC", L"Don't have an account? Sign Up!", WS_VISIBLE | WS_CHILD,
        50, 200, 300, 20, hWnd, (HMENU)STATIC_INFO, hInst, nullptr);
}
void CreateSignUpControls(HWND hWnd) {
    ShowWindow(hLoginButton, SW_HIDE);
    ShowWindow(hSignupButton, SW_HIDE);

    hInfoLabel = CreateWindowW(L"STATIC", L"Account Type: ", WS_VISIBLE | WS_CHILD,
        50, 20, 150, 20, hWnd, (HMENU)STATIC_INFO, hInst, nullptr);

    // Create a combo box for account type selection (Savings or Current)
    HWND hAccountTypeCombo = CreateWindowW(L"COMBOBOX", L"",
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
        200, 20, 200, 100, hWnd, nullptr, hInst, nullptr);

    // Add "Savings" and "Current" options to the combo box
    SendMessage(hAccountTypeCombo, CB_ADDSTRING, 0, (LPARAM)L"Savings");
    SendMessage(hAccountTypeCombo, CB_ADDSTRING, 0, (LPARAM)L"Current");
    SendMessage(hAccountTypeCombo, CB_SETCURSEL, 0, 0);  // Set "Savings" as the default option

    CreateWindowW(L"STATIC", L"Enter Account Number:", WS_VISIBLE | WS_CHILD,
        50, 70, 150, 20, hWnd, nullptr, hInst, nullptr);

    hAccountNumberEdit = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER,
        200, 70, 200, 20, hWnd, (HMENU)EDIT_ACCOUNT_NUMBER, hInst, nullptr);

    CreateWindowW(L"STATIC", L"Set PIN:", WS_VISIBLE | WS_CHILD,
        50, 120, 150, 20, hWnd, nullptr, hInst, nullptr);

    hPinEdit = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_PASSWORD,
        200, 120, 200, 20, hWnd, (HMENU)EDIT_PIN, hInst, nullptr);

    hCreateAccountButton = CreateWindowW(L"BUTTON", L"Create Account", WS_VISIBLE | WS_CHILD,
        150, 170, 150, 30, hWnd, (HMENU)BTN_CREATE_ACCOUNT, hInst, nullptr);

    CreateWindowW(L"STATIC", L"Already have an account? Login!", WS_VISIBLE | WS_CHILD,
        50, 220, 300, 20, hWnd, (HMENU)STATIC_INFO, hInst, nullptr);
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
            CreateSignUpControls(hWnd);
            break;

        case BTN_LOGIN:
            CreateLoginControls(hWnd);  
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
                 std::wofstream file("accounts.txt", std::ios::app);
                file << accountNumber << L" " << pin << L" Savings\n";  // Default account type: Savings
                file.close();

                MessageBox(hWnd, L"Account Created Successfully!", L"Success", MB_OK | MB_ICONINFORMATION);

                 ShowWindow(hWnd, SW_SHOW);
            }
            break;
        }
        case BTN_LOGIN_ACTION: {
            if (hAccountNumberEdit != nullptr && hPinEdit != nullptr) {
                WCHAR accountNumber[50], pin[10];
                GetWindowTextW(hAccountNumberEdit, accountNumber, 50);
                GetWindowTextW(hPinEdit, pin, 10);

                 if (verifyLogin(accountNumber, pin)) {
                     ShowWindow(hWnd, SW_HIDE); // Hide login window

                     HWND hMainMenuWnd = CreateWindowEx(
                        0, L"MainMenuClass", L"Main Menu", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                        300, 300, nullptr, nullptr, hInst, nullptr);

                    if (hMainMenuWnd == nullptr) {
                         DWORD error = GetLastError();
                        WCHAR errorMsg[100];
                        swprintf(errorMsg, 100, L"Failed to create main menu window. Error code: %lu", error);
                        MessageBox(hWnd, errorMsg, L"Error", MB_OK | MB_ICONERROR);
                    }
                    else {
                         CreateWindow(L"BUTTON", L"Logout", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                            50, 50, 100, 30, hMainMenuWnd, (HMENU)BTN_LOGOUT_ACTION, hInst, nullptr);
                        CreateWindow(L"BUTTON", L"Deposit", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                            50, 100, 100, 30, hMainMenuWnd, (HMENU)BTN_DEPOSIT_ACTION, hInst, nullptr);
                        CreateWindow(L"BUTTON", L"Withdraw", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                            50, 150, 100, 30, hMainMenuWnd, (HMENU)BTN_WITHDRAW_ACTION, hInst, nullptr);
                        CreateWindow(L"BUTTON", L"Transfer", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                            50, 200, 100, 30, hMainMenuWnd, (HMENU)BTN_TRANSFER_ACTION, hInst, nullptr);

                         ShowWindow(hMainMenuWnd, SW_SHOW);
                        UpdateWindow(hMainMenuWnd);

                         MessageBox(hWnd, L"Login Successful!", L"Success", MB_OK | MB_ICONINFORMATION);
                    }
                }
                else {
                    MessageBox(hWnd, L"Invalid Account Number or PIN.", L"Error", MB_OK | MB_ICONERROR);
                }
            }
            break;
        }
                             
        case BTN_LOGOUT_ACTION: {
            Logout(hWnd);   
            break;
        }

        case BTN_DEPOSIT_ACTION: {
            ShowDepositWindow();   
            break;
        }

        case BTN_WITHDRAW_ACTION: {
            ShowWithdrawWindow();  
            break;
        }

        case BTN_TRANSFER_ACTION: {
            ShowTransferWindow();  
            break;
        }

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

 void Logout(HWND hWnd) {
    MessageBox(hWnd, L"You have logged out.", L"Logout", MB_OK | MB_ICONINFORMATION);
    ShowWindow(hWnd, SW_HIDE);  
    ShowLoginWindow();  
}

 void ShowDepositWindow() {
 }

void ShowWithdrawWindow() {
 }

void ShowTransferWindow() {
 }

 void ShowLoginWindow() {
 }

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow) {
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

ATOM MyRegisterClass(HINSTANCE hInstance) {
    WNDCLASSEX wcex;
    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_WINDOWSPROJECT1));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_WINDOWSPROJECT1);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));
    return RegisterClassEx(&wcex);

}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow) {
    hInst = hInstance;

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 500, 400, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd) {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}
