#ifndef PHYSICSDATA_H
#define PHYSICSDATA_H

/// <summary>
/// Some physics data and logics is in here.
/// </summary>

#include <variant>
#include "/home/gram/myserver/Core/Utils/Math/Vectors.hpp"

struct MinToMax
{
	Vector3Float min;
	Vector3Float max;
};

struct BaseShapeInfo
{
	Vector3Float center; // 중심
	Vector3Float rotation;
};

struct Box : public BaseShapeInfo
{
	Vector3Float lengths; // x, y, z 길이 (음수 절대 금지!!)
	Vector3Float GetHalfLength() const;
	MinToMax GetMinToMax() const;

};

struct Sphere : public BaseShapeInfo
{
	float radius;
	MinToMax GetMinToMax() const;
};

struct Capsule : public BaseShapeInfo
{
	float radius;
	float height;
};


struct ObjectFlags
{
	bool useGravity;
	bool isKinematic;

	ObjectFlags() : useGravity(false), isKinematic(true) {}
	ObjectFlags(bool useGravity, bool isKinematic) : useGravity(useGravity), isKinematic(isKinematic) {}
	ObjectFlags(const ObjectFlags& other) : useGravity(other.useGravity), isKinematic(other.isKinematic) {}
	ObjectFlags& operator=(const ObjectFlags& other)
	{
		useGravity = other.useGravity;
		isKinematic = other.isKinematic;
		return *this;
	}
};


using Shape = std::variant<Box, Sphere>;
class ColliderObject
{
public:
	enum class Type {Box, Sphere, Capsule, Other};

private:
	Type type;
	Shape shape;
	ObjectFlags physicsFlag;
public:
	ColliderObject(const Type& type);
	ColliderObject(const Box& box);
	ColliderObject(const Sphere& sphere);
	//ColliderObject(const Capsule& capsule);
	virtual ~ColliderObject() = default;


	const Shape& GetShape() const;

	//template <typename T>
	//T* GetShape() { return std::get_if<T>(&shape); }
	//template <typename T>
	//const T* GetShapeOnlyRead() const { return std::get_if<T>(&shape); }

	const Type& GetType() const;

	void SetShape(const Box& box);
	void SetShape(const Sphere& sphere);
	//void SetShape(const Capsule& capsule);

	void Move(const Vector3Float& unit);
	void SetPos(const Vector3Float& pos);
	void SetRotation(const Vector3Float& rotation);

	const ObjectFlags& GetFlag() const;
	void SetFlag(const ObjectFlags& physicsFlag);

	MinToMax GetMinToMax() const;
};



#endif