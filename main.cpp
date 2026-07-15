// main.cpp: 演示 Common.h 中最基础的矩阵/坐标系工具的用法，使用最小依赖以便学习

#include <iostream>
#include <iomanip>
#include <print>
#include "Common.h"
#include "Render.h"

int main() {
	// 先运行演示（不依赖渲染）

	glm::mat4 m(
		1.0f, 4.0f, 5.0f, 8.0f,   // 第 1 列
		2.0f, 5.0f, 6.0f, 9.0f,   // 第 2 列
		3.0f, 6.0f, 7.0f, 10.0f,  // 第 3 列
		0.0f, 0.0f, 0.0f, 1.0f    // 第 4 列（这里示例补的是 w=1，最后一行）
	);
	Vector3f rotation(0.0f, 0.0f, glm::radians(45.0f)); // 绕 Z 轴旋转 45 度
	Vector3f translation(1.0f, 2.0f, 3.0f);


	Vector3f rotated = MakeRotation(rotation) * Vector4f(1.0f, 0.0f, 0.0f, 1.0f);
	std::print("After rotation:\n{} {} {}\n", rotated.x, rotated.y, rotated.z);

	Vector3f translated = MakeTranslation(translation) * Vector4f(1.0f, 0.0f, 0.0f, 1.0f);
	std::print("After translation:\n{} {} {}\n", translated.x, translated.y, translated.z);

	Vector3f scaled = MakeScale(2.0f) * Vector4f(1.0f, 0.0f, 0.0f, 1.0f);
	std::print("After scaling:\n{} {} {}\n", scaled.x, scaled.y, scaled.z);

	// 原有渲染流程
	Render render(1020, 600);
	render.run();

	return 0;
}
