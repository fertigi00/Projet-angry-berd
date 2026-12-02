#include "pch.h"
#include "Colision.h"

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

float Colision::GetGroundY() const
{
	return groundY;
}
