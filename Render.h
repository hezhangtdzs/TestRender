#pragma once
#include "Common.h"
#include <atomic>
class Render {
public:
	Render(int width, int height) :
		mViewportWidth(width),
		mViewportHeight(height) 
	{};
	~Render() = default;
	void run();
private:
	// Add any private members or methods here if needed
	Color RenderPixel(int x, int y);
	void RenderThread();

	std::atomic<int> mRenderPixelIndex{ 0 };
	uint32_t* mBuffer = nullptr;
	int mViewportWidth = 800;
	int mViewportHeight = 600;
};