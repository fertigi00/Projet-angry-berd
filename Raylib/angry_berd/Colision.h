#pragma once

#include "raylib.h"

class Colision
{
public:
	explicit Colision(float groundY = 0.0f);

	bool IsOnGround(const Vector3& position, float halfHeight) const;
	bool IsCollidingWithGround(const Vector3& position, float halfHeight) const;
	void ResolveGroundCollision(Vector3& position, float halfHeight) const;
	bool IsSphereCollidingWithCube(const Vector3& spherePosition, float sphereRadius,
		const Vector3& cubePosition, const Vector3& cubeHalfSize) const;

	float GetGroundY() const;

private:
	float groundY;
};
