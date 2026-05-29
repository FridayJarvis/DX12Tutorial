#include <windows.h>
#include <iostream>
#define MAX_NAME_STRING 256
#define HInstance() GetModuleHandle(NULL)

WCHAR WindowClass[MAX_NAME_STRING] = L"TutorialOneClass";
WCHAR WindowTitle[MAX_NAME_STRING] = L"Our First Window";

INT WindowWidth = 1366;
INT WindowHeigth = 768;

int CALLBACK WinMain(HINSTANCE, HINSTANCE, LPSTR, INT) {

	WNDCLASSEXW wcex{};
	wcex.cbSize = sizeof(WNDCLASSEXW);
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = HInstance();
	wcex.hCursor = LoadCursor(0, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)(GetStockObject(NULL_BRUSH));
	wcex.hIcon = LoadIcon(0, IDI_APPLICATION);
	wcex.hIconSm = LoadIcon(0, IDI_APPLICATION);
	wcex.lpszClassName = WindowClass;
	wcex.lpszMenuName = nullptr;
	wcex.lpfnWndProc = DefWindowProc;

	RegisterClassEx(&wcex);

	HWND hWnd = CreateWindow(WindowClass, WindowTitle, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, WindowWidth, WindowHeigth, nullptr,
		nullptr, HInstance(), nullptr);

	if (!hWnd) {
		MessageBox(0, L"Failed to create window!", 0, 0);
		return 0;
	}

	ShowWindow(hWnd, SW_SHOW);

	MSG msg{};
	while (msg.message != WM_QUIT) {
		if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) {
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}
	return 0;
}