#pragma once
#include "Ray.h"
class Camera
{
public:
	void Initialize(const Vector3f& position, const Vector3f& target, const Vector3f& up, 
		float fov, float nearPlane, float farPlane, int width, int height); 
	Ray GetRay(int x, int y);
private:
	Vector3f mPosition;
	Matrix4x4 mCombinedMatrix;
	Matrix4x4 mInCombinedMatrix;
};

