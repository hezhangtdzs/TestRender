#include "Camera.h"

void Camera::Initialize(const Vector3f& position, const Vector3f& target, const Vector3f& up, 
	float fov, float nearPlane, float farPlane, int width, int height)
{
	mPosition = position;
	// 构建观察矩阵，取景变换
	Matrix4x4 viewMatrix = glm::lookAtLH(mPosition, target, up);
	// 构建投影矩阵，投影变换
	Matrix4x4 projectionMatrix = glm::perspectiveLH_ZO(fov, (float)width / (float)height, nearPlane, farPlane);
	//构建视口矩阵，视口变换
	Matrix4x4 viewportMatrix = Matrix4x4(
		width / 2.0f, 0.0f, 0.0f, 0.0f,
		0.0f, -height / 2.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		width / 2.0f, height / 2.0f, 0.0f, 1.0f
	);

	//联合变换矩阵
	mCombinedMatrix = viewportMatrix * projectionMatrix * viewMatrix;
	//逆变换矩阵
	mInCombinedMatrix = glm::inverse(mCombinedMatrix);

}

Ray Camera::GetRay(int x, int y)
{
	Ray ray;
	ray.o = mPosition;
	Vector4f screenPos = Vector4f(x, y, 0.0f, 1.0f);
	Vector4f worldPos = mInCombinedMatrix * screenPos;
	worldPos /= worldPos.w; 
	ray.d = glm::normalize(Vector3f(worldPos.x, worldPos.y, worldPos.z) - mPosition);
	return ray;
}
