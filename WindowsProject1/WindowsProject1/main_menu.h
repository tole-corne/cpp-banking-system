#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include <windows.h>

// Define button action IDs (ensure these match with the IDs you use in your program)
#define BTN_LOGOUT_ACTION  1001
#define BTN_DEPOSIT_ACTION 1002
#define BTN_WITHDRAW_ACTION 1003
#define BTN_TRANSFER_ACTION 1004

// Function declarations for handling main menu operations
void ShowMainMenuWindow(HWND hWnd, HINSTANCE hInstance);
void Logout(HWND hWnd);
void ShowDepositWindow();
void ShowWithdrawWindow();
void ShowTransferWindow();
void ShowLoginWindow();

#endif // MAIN_MENU_H
