#include "pch.h"
#include "SceneManager.h"
#include "CollisionManager.h"
#include "ResourceManager.h"
#include "TitleScene.h"
#include "Game/Domain/GameSession.h"
#include "Game/Scenes/ClearScene.h"
#include "Game/Scenes/HangarScene.h"
#include "Game/Scenes/ResultScene.h"
#include "Game/Scenes/RunScene.h"

SceneManager::~SceneManager() = default;

void SceneManager::Init()
{
	m_session = std::make_unique<GameSession>();

	RegisterScene<TitleScene>(L"Title");
	RegisterScene<HangarScene>(L"Hangar", *m_session);
	RegisterScene<RunScene>(L"Run", *m_session);
	RegisterScene<ResultScene>(L"Result", *m_session);
	RegisterScene<ClearScene>(L"Codex", *m_session, true);
	RegisterScene<ClearScene>(L"Clear", *m_session);

	LoadScene(L"Title");
}

void SceneManager::LoadScene(const wstring& sceneName)
{
	auto iter = m_scenes.find(sceneName);
	if (iter == m_scenes.end())
		return;
	m_nextScene = iter->second.get();
}

void SceneManager::Release()
{
	GET_SINGLE(CollisionManager)->Clear();
	if (m_curScene != nullptr)
		m_curScene->Release();
	m_scenes.clear();
	m_curScene = nullptr;
	m_nextScene = nullptr;
	m_session.reset();
}

void SceneManager::Update()
{
	if (m_curScene != nullptr)
		m_curScene->Update();
}

void SceneManager::Render(HDC hdc)
{
	if (!m_curScene) return;
	struct UiFont
	{
		HFONT handle = ::CreateFontW(-13, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
			HANGEUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Malgun Gothic");
		~UiFont() { if (handle) ::DeleteObject(handle); }
	};
	static const UiFont font;
	auto previous = font.handle ? ::SelectObject(hdc, font.handle) : nullptr;
	m_curScene->Render(hdc);
	if (previous) ::SelectObject(hdc, previous);
}

void SceneManager::RemoveDeadObjects()
{
	if (m_curScene != nullptr)
		m_curScene->RemoveDeadObjects();
}

void SceneManager::Flush()
{
	if (m_curScene != nullptr)
		m_curScene->Flush();
	if (m_nextScene == nullptr)
		return;

	GET_SINGLE(CollisionManager)->Clear();
	if (m_curScene != nullptr)
		m_curScene->Release();

	m_curScene = m_nextScene;
	m_nextScene = nullptr;
	Time::Reset();

	m_curScene->Init();
	m_curScene->Flush();
}

void SceneManager::FixedUpdate(float dt)
{
	if (m_curScene != nullptr)
		m_curScene->FixedUpdate(dt);
}
