#ifndef PHYSICSMANAGER_H
#define PHYSICSMANAGER_H

#include <algorithm>
#include "PhysicsData.hpp"


namespace Collision
{
	inline const float defaultCorrection = 0.0005f;
	bool IsCollide(const ColliderObject& obj1, const ColliderObject& obj2, float correction);
	 
	Vector3Float GetNormal(const ColliderObject& pushed, const ColliderObject& obstacle); // 기본적으로 pushed가 받는 vector를 return
};

#endif