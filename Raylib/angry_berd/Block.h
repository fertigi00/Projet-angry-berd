#pragma once
#include "GameEntity.h"

class Block : public GameEntity
{
	void draw() const override;

	void registerPhysics() override;


};