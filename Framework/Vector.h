#pragma once

struct Vector2
{
	Vector2() = default;
	Vector2(float x, float y) : x(x), y(y) { }

	float x = 0.0f;
	float y = 0.0f;
};

struct Vector3
{
	Vector3() = default;
	Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
};

struct Color
{
	Color() = default;
	Color(float r, float g, float b, float a = 1.0f) : r(r), g(g), b(b), a(a) {}

	float r = 0.0f;
	float g = 0.0f;
	float b = 0.0f;
	float a = 1.0f;
};