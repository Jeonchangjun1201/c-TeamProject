#pragma once
#include "Object.h"

class UIElement : public Object
{
public:
	UIElement() = default;
	~UIElement() override = default;

	void Update() override;

	virtual bool HitTest(Vec2 point) const;
	bool IsHovered() const { return m_hovered; }
	bool IsPressed() const { return m_pressed; }
	bool IsEnabled() const { return m_enabled; }
	void SetEnabled(bool enabled) { m_enabled = enabled; }
	void SetAlpha(float alpha) { m_alpha = (alpha < 0.f) ? 0.f : (alpha > 1.f ? 1.f : alpha); }
	float GetAlpha() const { return m_alpha; }

protected:
	virtual void OnClick() {}

private:
	bool m_enabled = true;
	bool m_hovered = false;
	bool m_pressed = false;
	float m_alpha = 1.f;
};
