#include <windows.h>

HWND g_window1 = nullptr;
HWND g_window2 = nullptr;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
	if (msg == WM_DESTROY) {
		PostQuitMessage(0);
		return 0;
	}

	if (msg == WM_MOVE) {
		static int prevX = 500; // poprzednia pozycja X
		static int prevY = 300; // poprzednia pozycja Y


		int x = LOWORD(lp); // aktualna pozycja X
		int y = HIWORD(lp); // aktualna pozycja Y

		int new_x = 2 * prevX - x;
		int new_y = 2 * prevY - y;

		HWND which = (hwnd == g_window1) ? g_window2 : g_window1;

		RECT rect;
		GetWindowRect(which, &rect);
		int width = rect.right - rect.left;
		int height = rect.bottom - rect.top;

		MoveWindow(which, new_x, new_y, width, height, TRUE);
		return 0;
	}

	if (msg == WM_CTLCOLORSTATIC) {
		HDC hcd = (HDC)wp;
		SetBkColor(hcd, RGB(250, 192, 174));
		static HBRUSH brush = CreateSolidBrush(RGB(250, 192, 174));
		return (LRESULT)brush;
	}

	return DefWindowProcW(hwnd, msg, wp, lp);
}

void CreateBoard(HWND parent, HINSTANCE instance) {
	RECT client;
	GetClientRect(parent, &client);  
	int window_size = client.right;  
	int kafel = (window_size - 7 * 10) / 4;

	for (int rows = 0; rows < 4; rows++) {
		for (int cols = 0; cols < 4; cols++) {
			int X = 10 + cols * (kafel + 10);
			int Y = 10 + rows * (kafel + 10);
			CreateWindowExW(
				0, L"STATIC", nullptr,
				WS_CHILD | WS_VISIBLE,
				X, Y, kafel, kafel,
				parent, nullptr, instance, nullptr
			);
		}
	}
}


int WINAPI wWinMain(HINSTANCE instance,
	HINSTANCE /*prevInstance*/,
	LPWSTR /*command_line*/,
	int show_command)
{



	WNDCLASSEXW wc = {};
	wc.cbSize = sizeof(WNDCLASSEXW);
	wc.lpfnWndProc = WindowProc;		//   what  happens  with the  window when it is  moved clicked  or  smth 
	wc.hInstance = instance;			
	wc.lpszClassName = L"Window_nr_1";
	wc.hbrBackground = CreateSolidBrush(RGB(100, 277, 140));

	RegisterClassExW(&wc);
	HWND result = CreateWindowExW(
		0,
		L"Window_nr_1",
		L"SmallWindow",
		WS_OVERLAPPEDWINDOW,           // overlaped  windows  is  a  normal window, child is living inside a parent kawalek w srodku duzego okna
		CW_USEDEFAULT, CW_USEDEFAULT,
		200, 200,
		nullptr, nullptr, instance, nullptr
	);

	HWND result2 = CreateWindowExW(
		0,
		L"Window_nr_1",
		L"LargeWindow",
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT,
		400, 400,
		nullptr, nullptr, instance, nullptr
	);
	g_window1 = result;
	g_window2 = result2;
	
	ShowWindow(result, show_command);
	ShowWindow(result2, show_command);

	CreateBoard(result, instance);
	CreateBoard(result2, instance);

	MSG msg = {};

	while (GetMessageW(&msg, nullptr, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}
}