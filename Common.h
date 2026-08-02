#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <cmath>
#include <glm/ext.hpp>

inline constexpr float PI = glm::pi<float>();
using Vector3f = glm::vec3;
using Vector4f = glm::vec4;
using Color = glm::vec3;
using Matrix3x3 = glm::mat3;
using Matrix4x4 = glm::mat4;

//构造一个平移矩阵
inline Matrix4x4 MakeTranslation(const Vector3f& translation) {
	return Matrix4x4(
		1.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 1.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		translation.x, translation.y, translation.z, 1.0f
	);
}

//构造一个旋转矩阵，angle为旋转角度
inline Matrix4x4 MakeRotation(const Vector3f& angle) {
	float cx = cos(angle.x);
	float sx = sin(angle.x);
	float cy = cos(angle.y);
	float sy = sin(angle.y);
	float cz = cos(angle.z);
	float sz = sin(angle.z);
	Matrix4x4 rotationX(
		1.0f, 0.0f, 0.0f, 0.0f,
		0.0f, cx, sx, 0.0f,
		0.0f, -sx, cx, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f
	);
	Matrix4x4 rotationY(
		cy, 0.0f, -sy, 0.0f,
		0.0f, 1.0f, 0.0f, 0.0f,
		sy, 0.0f, cy, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f
	);
	Matrix4x4 rotationZ(
		cz, sz, 0.0f, 0.0f,
		-sz, cz, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f
	);
	return rotationZ * rotationY * rotationX;
}

//构造一个等比例缩放矩阵
inline Matrix4x4 MakeScale(const float& scale) {
	return Matrix4x4(
		scale, 0.0f, 0.0f, 0.0f,
		0.0f, scale, 0.0f, 0.0f,
		0.0f, 0.0f, scale, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f
	);
}

//构造一个世界矩阵，包含平移、旋转和缩放
inline Matrix4x4 MakeWorldMatrix(const Vector3f& translation, const Vector3f& rotation, const float& scale) {
	return MakeTranslation(translation) * MakeRotation(rotation) * MakeScale(scale);
}

//建系算法
inline Matrix3x3 MakeCoordinateSystem(const Vector3f& w) {
	
	Vector3f x{ 0.0f, 1.0f, 0.0f };
	if (glm::dot(x, w) > 0.999f) {
		x = Vector3f(1.0f, 0.0f, 0.0f);
	}
	Vector3f u = glm::normalize(glm::cross(x, w));
	Vector3f v = glm::normalize(glm::cross(u, w));
	return Matrix3x3(u,v,w);
}