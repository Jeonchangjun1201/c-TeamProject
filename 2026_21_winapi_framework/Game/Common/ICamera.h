#pragma once
#include "Vec2.h"

class ICamera
{
public:
	virtual ~ICamera() = default;
	virtual Vec2 WorldToScreen(Vec2 worldPos) const = 0;
	virtual Vec2 ScreenToWorld(Vec2 screenPos) const = 0;
	virtual Vec2 GetPos() const = 0;
	virtual bool IsVisible(Vec2 worldPos, float margin = 48.f) const = 0;
};
