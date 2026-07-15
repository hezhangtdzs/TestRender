#include "Render.h"
#include <glm/glm.hpp>
#include <thread>
#include <vector>
#include <MiniFB.h>
void Render::run()
{
	struct mfb_window* window = mfb_open_ex("my display", mViewportWidth, mViewportHeight, MFB_WF_RESIZABLE);
	if (window == NULL)
		return;

	mBuffer = static_cast<uint32_t*>(malloc(sizeof(uint32_t) * mViewportWidth * mViewportHeight));

	int numThreads = std::thread::hardware_concurrency();
	std::vector<std::jthread> RenderThreads;
	for (int i = 0; i < numThreads; ++i) {
		RenderThreads.emplace_back(&Render::RenderThread, this);
	}


	mfb_update_state state;
	do {
		// TODO: add some fancy rendering to the buffer of size mViewportWidth * mViewportHeight

		state = mfb_update_ex(window, mBuffer, mViewportWidth, mViewportHeight);

		if (state != MFB_STATE_OK)
			break;

	} while (mfb_wait_sync(window));

	free(mBuffer);
	mBuffer = NULL;
	window = NULL;

}

Color Render::RenderPixel(int x, int y)
{
	float r = static_cast<float>(x) / mViewportWidth;
	float g = static_cast<float>(y) / mViewportHeight;
	float b = 0.0f;

	return Color(r, g, b);
}

void Render::RenderThread()
{
	while (true)
	{       
		int pixelIndex = mRenderPixelIndex.fetch_add(1);
		if (pixelIndex >= mViewportWidth * mViewportHeight)
			break;
		int x = pixelIndex % mViewportWidth;
		int y = pixelIndex / mViewportWidth;
		Color color = RenderPixel(x, y);
		uint32_t red = glm::clamp(static_cast<uint32_t>(color.r * 255.0f), 0u, 255u);
		uint32_t green = glm::clamp(static_cast<uint32_t>(color.g * 255.0f), 0u, 255u);
		uint32_t blue = glm::clamp(static_cast<uint32_t>(color.b * 255.0f), 0u, 255u);
		std::this_thread::sleep_for(std::chrono::milliseconds(1)); // Simulate some work being done
		mBuffer[y * mViewportWidth + x] = 0xFF000000 | (red << 16) | (green << 8) | blue;
	}
}
