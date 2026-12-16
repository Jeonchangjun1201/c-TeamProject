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
	void SetShakeOffset(Vec2 offset) { m_shakeOffset = offset; }
private:
	Vec2		m_shakeOffset = {};
	float		m_physicsAccum = 0.f;
	// ∫Ò∆Æ∏ 
	HBITMAP m_hBackBit;
	HDC		m_hBackDC;
	HWND	m_hWnd;
	HDC		m_hDC;
	//GameScene m_gameScene;
	//Object m_obj;
};
