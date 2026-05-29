#include "pch.h"
#include <iostream>

/*----------------------------------------*/
/*Global Variables						  */
/*----------------------------------------*/
#pragma region GlobalVariables
WCHAR		WindowClass[MAX_NAME_STRING];
WCHAR		WindowTitle[MAX_NAME_STRING];

INT			WindowWidth;
INT			WindowHeigth;

HICON		hIcon;
#pragma endregion
/*----------------------------------------*/


/*----------------------------------------*/
/*Pre-declarations						  */
/*----------------------------------------*/
#pragma region Pre-Declarations

VOID InitializeVariables();
VOID CreateWindowClass();
VOID InitializeWindow();
VOID MessageLoop();

#pragma endregion
/*----------------------------------------*/

WCHAR WindowClass[MAX_NAME_STRING] = L"TutorialOneClass";
WCHAR WindowTitle[MAX_NAME_STRING] = L"Our First Window";

/*----------------------------------------*/
/*Opearaions						  */
/*----------------------------------------*/
#pragma region Operations

int CALLBACK WinMain(HINSTANCE, HINSTANCE, LPSTR, INT) {

	InitializeVariables();

	CreateWindowClass();

	InitializeWindow();

	MessageLoop();

}

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	}
	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

#pragma endregion
/*----------------------------------------*/


/*----------------------------------------*/
/*Functions     						  */
/*----------------------------------------*/
#pragma region Functions
VOID InitializeVariables() {
	LoadString(HInstance(), IDS_PERGAMENAME, WindowTitle, MAX_NAME_STRING);
	LoadString(HInstance(), IDS_WNDCLASS, WindowClass, MAX_NAME_STRING);

	hIcon = LoadIcon(HInstance(), MAKEINTRESOURCE(IDI_MAINICON));

	WindowHeigth = 600;
	WindowWidth = 800;
}

VOID CreateWindowClass() {
	/* - Creation window class - */
	WNDCLASSEXW wcex{};
	wcex.cbSize = sizeof(WNDCLASSEXW);
	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = HInstance();
	wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)(GetStockObject(NULL_BRUSH));
	wcex.hIcon = hIcon;
	wcex.hIconSm = hIcon;
	wcex.lpszClassName = WindowClass;
	wcex.lpszMenuName = nullptr;
	wcex.lpfnWndProc = WndProc;

	RegisterClassEx(&wcex);
}

VOID InitializeWindow() {
	HWND hWnd = CreateWindow(WindowClass, WindowTitle, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, WindowWidth, WindowHeigth, nullptr,
		nullptr, HInstance(), nullptr);

	if (!hWnd) {
		MessageBox(0, L"Failed to create window!", 0, 0);
		PostQuitMessage(0);
	}

	ShowWindow(hWnd, SW_SHOW);
	UpdateWindow(hWnd);
}

VOID MessageLoop() {
	MSG msg{};
	while (msg.message != WM_QUIT) {
		if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) {
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}
	return 0;
}
#pragma endregion
/*----------------------------------------*/