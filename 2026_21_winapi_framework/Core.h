#pragma once
//#include "Object.h"
//#include "GameScene.h"
class Core
{
	DECLARE_SINGLE(Core);
public:
	bool Init(HWND hWnd);
	void GameLoop(); 
	void CleanUp();
private:
	void MainUpdate();
	void MainRender();
	void CreateBackBuffer();
	void ReleaseBackBuffer();
public:
	HWND GetHwnd() const { return m_hWnd; }
	HDC  GetMainDC() const { return m_hDC; }
	void SetSubHwnd(HWND hWnd)
	{
		m_hSubWnd = hWnd;
		m_hSubDC = ::GetDC(m_hSubWnd);
	}
	HDC GetTempDC() const { return m_hTempDC; }
	HDC GetAlphaDC() const { return m_hAlphaDC; }
	void SetShakeOffset(Vec2 offset) { m_shakeOffset = offset; }
	Vec2 GetShakeOffset() const { return m_shakeOffset; }
private:
	Vec2		m_shakeOffset = {};
	float		m_physicsAccum = 0.f;
	HDC			m_hAlphaDC = nullptr;
	HBITMAP     m_hAlphaBit = nullptr;
	HBITMAP		m_hOldAlphaBit = nullptr;
	HDC     m_hTempDC = nullptr;
	HBITMAP m_hTempBit = nullptr;
	HBITMAP m_hOldTempBit = nullptr;
	// ∫Ò∆Æ∏ 
	HBITMAP m_hBackBit;
	HDC		m_hBackDC;
	HWND	m_hWnd;
	HDC		m_hDC;
	HWND m_hSubWnd;
	HDC  m_hSubDC;
	//GameScene m_gameScene;
	//Object m_obj;
};
