#pragma once
#include "Object.h"
#include "Game/Domain/Progression.h"

class CodexPanel final : public Object
{
public:
	explicit CodexPanel(const Progression& progression);
	void SetOpen(bool open) { m_open = open; }
	bool IsOpen() const { return m_open; }
	void Toggle() { m_open = !m_open; }

	void Update() override;
	void Render(HDC hdc) override;

private:
	const Progression& m_progression;
	bool m_open = false;
	int m_bandFilter = 0; // 0 = all, else DEPTH_BANDS index+1 style: 0 all
};
