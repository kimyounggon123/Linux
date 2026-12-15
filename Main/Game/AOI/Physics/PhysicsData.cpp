#include "PhysicsData.hpp"

Vector3Float Box::GetHalfLength() const { return lengths * 0.5f; }
MinToMax Box::GetMinToMax() const { return MinToMax{ center - GetHalfLength() , center + GetHalfLength()}; }
MinToMax Sphere::GetMinToMax() const
{ 
	Vector3Float expand = { radius, radius, radius };
	return MinToMax{center - expand, center + expand};
}

const float unit = 2.0f;

ColliderObject::ColliderObject(const Type& type): type(type)
{

	switch (type)
	{
	case Type::Box:
		shape = Box{ Vector3Float::Zero(), Vector3Float::Zero(), {unit, unit, unit}};
		break;
	case Type::Sphere:
		shape = Sphere{ Vector3Float::Zero(), Vector3Float::Zero(), unit};
		break;
	case Type::Capsule:
		//shape = Capsule{ baseCenter, baseRotation, unit, unit };
		break;
	}
}

ColliderObject::ColliderObject(const Box& box) : type(Type::Box), shape(box) {}
ColliderObject::ColliderObject(const Sphere& sphere): type(Type::Sphere), shape(sphere) {}
//ColliderObject::ColliderObject(const Capsule& capsule): type(Type::Capsule), shape(capsule) {}

void ColliderObject::SetShape(const Box& box) { type = Type::Box; shape = box; }
void ColliderObject::SetShape(const Sphere& sphere) { type = Type::Sphere; shape = sphere; }
//void ColliderObject::SetShape(const Capsule& capsule) { type = Type::Capsule; shape = capsule; }

void ColliderObject::Move(const Vector3Float& unit)
{
	// 공통 shape data인 center를 사용하므로 visit 사용
	// 다만 실제 Shape는 타입마다 다를 수 있기에 auto로 유연하게 처리
	std::visit(
		[&unit](auto& shape)
		{
			shape.center += unit;
		}, shape
	);
}
void ColliderObject::SetPos(const Vector3Float& pos)
{
	// 공통 shape data인 center를 사용하므로 visit 사용
	std::visit(
		[&pos](auto& shape)
		{
			shape.center = pos;
		}, shape
	);
}
void ColliderObject::SetRotation(const Vector3Float& rotation)
{
	std::visit(
		[&rotation](auto& shape)
		{
			shape.rotation = rotation;
		}, shape
	);
}
const ObjectFlags& ColliderObject::GetFlag() const { return physicsFlag; }
void ColliderObject::SetFlag(const ObjectFlags& physicsFlag) { this->physicsFlag = physicsFlag; }

const Shape& ColliderObject::GetShape() const { return shape; }
const ColliderObject::Type& ColliderObject::GetType() const { return type; }


MinToMax ColliderObject::GetMinToMax() const
{
	MinToMax minmax = {0.0f, 0.0f, 0.0f};
	std::visit([&minmax](auto& shape)
		{
			minmax = shape.GetMinToMax();
		},
		shape
	);
	return minmax;
}