#pragma once
class Window
{
public:
	Window();
	~Window();
public:
	int Run(HINSTANCE hInstance, int nCmdShow);
private:
	ATOM MyRegisterClass();
	void Create();
	void Show(int nCmdShow);
	int MessageLoop();
	static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
	HINSTANCE m_hInst;
	HWND	  m_hWnd;
	inline static const wchar_t* CLASS_NAME = L"FrameWork";
};