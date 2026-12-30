#pragma once
#include <string>
#include "Render/Render.h"

class Button
{
	int x, y, w, h;   // 512x512 units, (x, y) = bottom-left corner
	std::string label;

public:
	bool contains(int mx, int my) const;
	void draw() const;
};