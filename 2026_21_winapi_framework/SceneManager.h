#pragma once
//class Scene; // 클래스 전방선언
#include "Scene.h"
#include "Game/Domain/GameSession.h"
#include "Game/Save/ISaveStorage.h"

template<typename T>
concept SceneType = std::is_convertible_v<T*, Scene*>;
class SceneManager
{
	DECLARE_SINGLE(SceneManager);
public:
	~SceneManager();
	void Init();
	void Update(); // 현재씬아 update();
	void Render(HDC hdc);
	void Release();
	void RemoveDeadObjects();
	void Flush();
	void FixedUpdate(float dt);
public:
	void LoadScene(const wstring& sceneName);
	Scene* GetCurScene() const { return m_curScene; }
private:
	template<SceneType T, typename... Args>
	void RegisterScene(const wstring& sceneName, Args&&... args)
	{
		if (m_scenes.contains(sceneName))
			return;
		m_scenes[sceneName] = std::make_unique<T>(std::forward<Args>(args)...);
	}
private:
	std::unique_ptr<ISaveStorage> m_saveStorage;
	std::unique_ptr<GameSession>  m_session;
	Scene* m_curScene = nullptr;
	Scene* m_nextScene = nullptr;
	std::unordered_map<wstring, std::unique_ptr<Scene>> m_scenes;
};

