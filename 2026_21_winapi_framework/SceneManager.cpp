#include "pch.h"
#include "SceneManager.h"
#include "CollisionManager.h"
#include "ResourceManager.h"
#include "TitleScene.h"
#include "Game/Domain/GameSession.h"
#include "Game/Save/SaveFile.h"
#include "Game/Scenes/ClearScene.h"
#include "Game/Scenes/HangarScene.h"
#include "Game/Scenes/ResultScene.h"
#include "Game/Scenes/RunScene.h"

SceneManager::~SceneManager() = default;

void SceneManager::Init()
{
	fs::path savePath = GET_SINGLE(ResourceManager)->GetResPath().parent_path() / L"core_breaker.sav";
	m_saveStorage = std::make_unique<SaveFile>(savePath);
	m_session = std::make_unique<GameSession>(m_saveStorage.get());

	RegisterScene<TitleScene>(L"Title");
	RegisterScene<HangarScene>(L"Hangar", *m_session);
	RegisterScene<RunScene>(L"Run", *m_session);
	RegisterScene<ResultScene>(L"Result", *m_session);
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
	m_saveStorage.reset();
}

void SceneManager::Update()
{
	if (m_curScene != nullptr)
		m_curScene->Update();
}

void SceneManager::Render(HDC hdc)
{
	if (m_curScene != nullptr)
		m_curScene->Render(hdc);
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
