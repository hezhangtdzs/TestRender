#include "Render.h"
#include <glm/glm.hpp>
#include <thread>
#include <vector>
#include <MiniFB.h>

Render::Render(int width, int height): 
	mViewportWidth(width),mViewportHeight(height) {
	// 初始化场景相机，配置观察空间、投影参数以及视口尺寸。
	// 这些参数共同定义了从世界空间到屏幕空间的坐标变换：
	//
	// - position: 相机位于世界空间，沿 +Z 轴方向观察原点。
	// - target  : 相机朝向 -Z 轴方向（指向屏幕内部），即看向场景中心。
	// - up      : 世界空间 +Y 轴为相机的上方向。
	// - fov     : 垂直视场角，决定透视投影的缩放比例。
	// - nearPlane / farPlane: 近平面、远平面，定义可见深度范围。
	// - width / height: 当前渲染视口的分辨率，用于计算宽高比。
	mCamera.Initialize(
		Vector3f(10.0f, 5.0f, 20.0f),  // position  : 相机位置
		Vector3f(10.0f, 10.0f, 30.0f), // target    : 相机朝向
		Vector3f(0.0f, 1.0f, 0.0f),  // up        : 上方向向量
		glm::radians(60.0f),                       // fov       : 垂直视场角（度）
		0.1f,                        // nearPlane : 近平面距离
		100.0f,                      // farPlane  : 远平面距离
		width,                       // width     : 视口宽度
		height                       // height    : 视口高度
	);

}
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
	Ray ray = mCamera.GetRay(x, y);
	Color color = ray.d * 0.5f + 0.5f;
	return color;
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
		mBuffer[y * mViewportWidth + x] = 0xFF000000 | (red << 16) | (green << 8) | blue;
	}
}
