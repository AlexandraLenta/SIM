#pragma once
#include <string>
#include "Render/Render.h"

class Button
{
public:
	Button(float x, float y, float w, float h, std::string labl, physx::PxVec3 baseColor = { 0.2f, 0.3f, 0.6f }, physx::PxVec3 hoverColor = { 0.4f, 0.6f, 1.f }, physx::PxVec3 textColor = { 1.f, 1.f, 1.f });

	// whether a certain poistion on screen is inside the button
	bool contains(int mx, int my) const;
	void draw(bool hover = false) const;

private:
	float cx, cy; // center of the button, as fraction [0, 1]
	float w, h; //  size, as fraction of window height [0, 1]

	struct Rect { float x, y, w, h; }; // return type for position & size

	std::string label;

	physx::PxVec3 _baseColor = { 0.2f, 0.3f, 0.6f };
	physx::PxVec3 _hoverColor = { 0.4f, 0.6f, 1.f };

	physx::PxVec3 _textColor = { 1.f, 1.f, 1.f };

public:

	// top-left corner origin
	Rect rect() const {
		const float W = static_cast<float>(glutGet(GLUT_WINDOW_WIDTH));
		const float H = static_cast<float>(glutGet(GLUT_WINDOW_HEIGHT));
		return { cx * W - w * H / 2, cy * H - h * H / 2, w * H, h * H };
	}
};