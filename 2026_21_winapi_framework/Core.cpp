#include "pch.h"
#include "Core.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "CollisionManager.h"
#include "SoundManager.h"
void Core::MainUpdate()
{
	Time::Update();
	Input::Update();
	// ���� ����
	GET_SINGLE(SceneManager)->Update();
	// ����: ���� �ð���ŭ 1/60�ʾ�(���� �������� �⺻�� 60)
	m_physicsAccum += fDT;                            
	while (m_physicsAccum >= FIXED_DT)
	{
		// �� -> �ӵ� -> ��ġ (�̰� �����Ѵٰ� �Ѵ�)
		GET_SINGLE(SceneManager)->FixedUpdate(FIXED_DT);   
		// ��ħ -> �о��(Resolve) -> Enter/Stay/Exit
		GET_SINGLE(CollisionManager)->Update();            
		m_physicsAccum -= FIXED_DT;
	}
	// �����̺�Ʈ ó��
	GET_SINGLE(SceneManager)->Flush();
	GET_SINGLE(SoundManager)->Update();
	GET_SINGLE(SceneManager)->LateUpdate();
	// ������ ��û�� Sound��û �ؿ��� �޾��ֱ�
}
bool Core::Init(HWND hWnd)
{
	//float f;
	//int* a = (int*)&f;

	// ���� �Ŵ��������
	// ���ð�
	// input
	// delta time
	m_hWnd = hWnd;
	m_hDC = ::GetDC(m_hWnd);
	::SetStretchBltMode(m_hDC, COLORONCOLOR);

	Time::Init();
	GET_SINGLE(ResourceManager)->Init();
	GET_SINGLE(SoundManager)->Init();
	GET_SINGLE(SceneManager)->Init();
	CreateBackBuffer();
	return true;
}
void Core::CleanUp()
{
	//m_gameScene.Release();
	GET_SINGLE(SceneManager)->Release();
	GET_SINGLE(SoundManager)->Release();
	GET_SINGLE(ResourceManager)->Release();
	ReleaseBackBuffer();
	::ReleaseDC(m_hSubWnd, m_hSubDC);
	::ReleaseDC(m_hWnd, m_hDC);
}


void Core::ReleaseBackBuffer()
{
	::DeleteDC(m_hAlphaDC);
	::DeleteObject(m_hAlphaBit);

	::DeleteDC(m_hTempDC);
	::DeleteObject(m_hTempBit);

	::DeleteDC(m_hBackDC);
	::DeleteObject(m_hBackBit);
}
void Core::CreateBackBuffer()
{
	m_hBackBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH, WINDOW_HEIGHT);
	m_hBackDC = ::CreateCompatibleDC(m_hDC);
	::SelectObject(m_hBackDC, m_hBackBit);

	m_hTempBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH, WINDOW_HEIGHT);
	m_hTempDC = ::CreateCompatibleDC(m_hDC);
	m_hOldTempBit = (HBITMAP)::SelectObject(m_hTempDC, m_hTempBit);

	m_hAlphaBit = ::CreateCompatibleBitmap(m_hDC, 1, 1);
	m_hAlphaDC = ::CreateCompatibleDC(m_hDC);
	m_hOldAlphaBit = (HBITMAP)::SelectObject(m_hAlphaDC, m_hAlphaBit)
;

	//// ��Ƽ ������ ����
	//m_hBackBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH + MAIN_OFFSET, WINDOW_HEIGHT);
	//m_hBackDC = ::CreateCompatibleDC(m_hDC);
	//::SelectObject(m_hBackDC, m_hBackBit);
	//::SetViewportOrgEx(m_hBackDC, MAIN_OFFSET, 0, nullptr);
}

void Core::MainRender()
{
	//::SetWindowPos();
	//::MoveWindow();
	::PatBlt(m_hBackDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, WHITENESS); // �� ä�ﶧ
	GET_SINGLE(SceneManager)->Render(m_hBackDC);
	//::BitBlt(m_hDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, m_hBackDC, 0, 0, SRCCOPY);
	const int dstW = WINDOW_WIDTH * SCALE;
	const int dstH = WINDOW_HEIGHT * SCALE;
	const int ox = (int)std::round(m_shakeOffset.x * SCALE);
	const int oy = (int)std::round(m_shakeOffset.y * SCALE);
	if (ox != 0 || oy != 0)
	{
		if (ox > 0) ::PatBlt(m_hDC, 0, 0, ox, dstH, BLACKNESS);
		else if (ox < 0) ::PatBlt(m_hDC, dstW + ox, 0, -ox, dstH, BLACKNESS);
		if (oy > 0) ::PatBlt(m_hDC, 0, 0, dstW, oy, BLACKNESS);
		else if (oy < 0) ::PatBlt(m_hDC, 0, dstH + oy, dstW, -oy, BLACKNESS);
	}
	::StretchBlt(m_hDC, ox, oy, dstW, dstH,
				m_hBackDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, SRCCOPY);
	
	//::PatBlt(m_hBackDC, -MAIN_OFFSET, 0, WINDOW_WIDTH + MAIN_OFFSET, WINDOW_HEIGHT, WHITENESS); // �� ä�ﶧ
	//GET_SINGLE(SceneManager)->Render(m_hBackDC);
	//::BitBlt(m_hDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, m_hBackDC, 0, 0, SRCCOPY);
	//::BitBlt(m_hSubDC , 0, 0, SUB_WIDTH, WINDOW_HEIGHT, m_hBackDC, -MAIN_OFFSET, 0, SRCCOPY);

	//::Patblt(); // ��ĥ�Ҷ�
	//::Bitblt(); // �׳� �ű涧
	//::TransparentBlt(); // �� ���� + ����
	//::StretchBlt(); // Ȯ�� ���, ����(flip)
	//::PlgBlt(); // ȸ�� + ����ũ
	//::AlphaBlend(); // ���İ� �����Ҷ�
}






void Core::GameLoop()
{
	MainUpdate();
	MainRender();
}



