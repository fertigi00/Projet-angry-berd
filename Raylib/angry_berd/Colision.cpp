#include "pch.h"
#include "Colision.h"
#include <algorithm>

Colision::Colision(float groundY)
	: groundY(groundY)
{
}

bool Colision::IsOnGround(const Vector3& position, float halfHeight) const
{
	return position.y - halfHeight <= groundY;
}

bool Colision::IsCollidingWithGround(const Vector3& position, float halfHeight) const
{
	return position.y - halfHeight < groundY;
}

void Colision::ResolveGroundCollision(Vector3& position, float halfHeight) const
{
	if (IsCollidingWithGround(position, halfHeight))
	{
		position.y = groundY + halfHeight;
	}
}

bool Colision::IsSphereCollidingWithCube(const Vector3& spherePosition, float sphereRadius,
	const Vector3& cubePosition, const Vector3& cubeHalfSize) const
{
	const Vector3 closestPoint = {
		std::clamp(spherePosition.x, cubePosition.x - cubeHalfSize.x, cubePosition.x + cubeHalfSize.x),
		std::clamp(spherePosition.y, cubePosition.y - cubeHalfSize.y, cubePosition.y + cubeHalfSize.y),
		std::clamp(spherePosition.z, cubePosition.z - cubeHalfSize.z, cubePosition.z + cubeHalfSize.z)
	};

	const float dx = spherePosition.x - closestPoint.x;
	const float dy = spherePosition.y - closestPoint.y;
	const float dz = spherePosition.z - closestPoint.z;

	return dx * dx + dy * dy + dz * dz <= sphereRadius * sphereRadius;
}

float Colision::GetGroundY() const
{
	return groundY;
}
