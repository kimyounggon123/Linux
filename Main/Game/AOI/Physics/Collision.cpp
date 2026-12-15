#include "Collision.hpp"

// for hiding function  
namespace PhysicsMechanism
{
	// 함수 override를 통한 visit 호출이므로 여기 모든 함수 이름은 IsCollide 으로 통일하세요.

	// 판정을 널널하게 할려면 correction을 + / 빡빡하게 할 경우 - 하는 것이 좋음
	bool IsCollide(const Box& box1, const Box& box2, float correction)
	{
		Vector3Float halfLengthBox1 = box1.GetHalfLength();
		Vector3Float halfLengthBox2 = box2.GetHalfLength();

		Vector3Float overlap = {
				(halfLengthBox1.x + halfLengthBox2.x) - correction,
				(halfLengthBox1.y + halfLengthBox2.y) - correction,
				(halfLengthBox1.z + halfLengthBox2.z) - correction
		};

		bool xCollide = std::abs(box1.center.x - box2.center.x) < overlap.x;
		bool yCollide = std::abs(box1.center.y - box2.center.y) < overlap.y;
		bool zCollide = std::abs(box1.center.z - box2.center.z) < overlap.z;

		return xCollide && yCollide && zCollide;
	}

	bool IsCollide(const Sphere& sphere1, const Sphere& sphere2, float correction)
	{
		float collideFlag = std::max(0.0f, sphere1.radius + sphere2.radius - correction);
		return Vector3Util::DistanceSquared(sphere1.center, sphere2.center) < collideFlag * collideFlag;
	}

	bool IsCollide(const Box& box, const Sphere& sphere, float correction)
	{
		// box에서 가장 큰 값, 작은 값을 추출
		Vector3Float minPos = box.center - box.GetHalfLength();
		Vector3Float maxPos = box.center + box.GetHalfLength();

		// 구 중심과 비교해 각 축마다 가까운 값을 return
		/* 
			clamp: value, low, high 
			value < low일 경우 low return
			value > high일 경우 high return
			low <= value <= high이면  value return
		*/
		Vector3Float closest = { std::clamp(sphere.center.x, minPos.x, maxPos.x), std::clamp(sphere.center.y, minPos.y, maxPos.y), std::clamp(sphere.center.z, minPos.z, maxPos.z) };
		
		// 위의 값 좌표와 비교해 중심과의 차를 추출
		Vector3Float gapVector = sphere.center - closest;
		float distanceSqrt = Vector3Util::LengthSquared(gapVector);
		float radius = std::max(0.0f, sphere.radius - correction);

		return distanceSqrt < radius * radius;
	}
	bool IsCollide(const Sphere& sphere, const Box& box, float correction)
	{
		return IsCollide(box, sphere, correction);
	}

	Vector3Float GetNormal(const Box& pushed, const Box& obstacle)
	{
		Vector3Float d = obstacle.center - pushed.center;
		Vector3Float overlap = pushed.GetHalfLength() + obstacle.GetHalfLength() - d.GetABS();

		Vector3Float retval = { 0.0f, 0.0f, 0.0f };
		// 겹침이 가장 얕은 쪽으로 push
		if (overlap.x <= overlap.y && overlap.x <= overlap.z)
			retval = d.x >= 0.0f ? Vector3Float{ -1.0f, 0.0f, 0.0f } : Vector3Float{ 1.0f, 0.0f, 0.0f };
		else if (overlap.y <= overlap.x && overlap.y <= overlap.z)
			retval = d.y >= 0.0f ? Vector3Float{ 0.0f, -1.0f, 0.0f } : Vector3Float{ 0.0f, 1.0f, 0.0f };
		else if (overlap.z <= overlap.x && overlap.z <= overlap.y)
			retval = d.z >= 0.0f ? Vector3Float{ 0.0f, 0.0f, -1.0f } : Vector3Float{ 0.0f, 0.0f, 1.0f };

		return retval;
	}

	Vector3Float GetNormal(const Sphere& pushed, const Sphere& obstacle)
	{
		Vector3Float n = pushed.center - obstacle.center;
		float lenSq = Vector3Util::LengthSquared(n);
		if (lenSq <= 1e-6f)
		{
			// 두 중심이 너무 가까운 예외 상황
			return Vector3Float{ 0.0f, 1.0f, 0.0f };
		}

		float invLen = 1.0f / std::sqrt(lenSq);
		return n * invLen;
	}

	Vector3Float GetNormal(const Box& pushed, const Sphere& obstacle)
	{
		Vector3Float halfLengths = pushed.GetHalfLength();
		Vector3Float closest = 
			{	std::clamp(obstacle.center.x, pushed.center.x - halfLengths.x, pushed.center.x + halfLengths.x),
				std::clamp(obstacle.center.y, pushed.center.y - halfLengths.y, pushed.center.y + halfLengths.y),
				std::clamp(obstacle.center.z, pushed.center.z - halfLengths.z, pushed.center.z + halfLengths.z)
			};

		// 박스가 구를 밀어내는 방향 (closest -> sphere.center)
		Vector3Float n = obstacle.center - closest;
		float lenSq = Vector3Util::LengthSquared(n);
		if (lenSq > 1e-6f)
		{
			// 두 중심이 너무 가까운 경우
			float invLen = 1.0f / std::sqrt(lenSq);
			return n * invLen;
		}

		// 구 중심이 박스 내부에 완전히 들어간 경우: 가장 가까운 면의 법선으로 fallback
		Vector3Float d = obstacle.center - pushed.center;
		Vector3Float overlap = pushed.GetHalfLength() - d.GetABS();

		// 겹침이 가장 얕은 쪽으로 push
		Vector3Float retval = { 0.0f, 0.0f, 0.0f };
		if (overlap.x <= overlap.y && overlap.x <= overlap.z)
			retval = d.x >= 0.0f ? Vector3Float{ -1.0f, 0.0f, 0.0f } : Vector3Float{ 1.0f, 0.0f, 0.0f };
		else if (overlap.y <= overlap.x && overlap.y <= overlap.z)
			retval = d.y >= 0.0f ? Vector3Float{ 0.0f, -1.0f, 0.0f } : Vector3Float{ 0.0f, 1.0f, 0.0f };
		else if (overlap.z <= overlap.x && overlap.z <= overlap.y)
			retval = d.z >= 0.0f ? Vector3Float{ 0.0f, 0.0f, -1.0f } : Vector3Float{ 0.0f, 0.0f, 1.0f };
		return retval;
	}

	Vector3Float GetNormal(const Sphere& pushed, const Box& obstacle) { return GetNormal(obstacle, pushed); }
}

namespace Collision
{
	bool IsCollide(const ColliderObject& obj1, const ColliderObject& obj2, float correction)
	{
		//const Box* box1 = obj1.GetShapeOnlyRead<Box>(); const Box* box2 = obj2.GetShapeOnlyRead<Box>();
		//const Sphere* sphere1 = obj1.GetShapeOnlyRead<Sphere>(); const Sphere* sphere2 = obj2.GetShapeOnlyRead<Sphere>();
		//const Capsule* capsule1 = obj1.GetShapeOnlyRead<Capsule>(); const Capsule* capsule2 = obj2.GetShapeOnlyRead<Capsule>();


		// shape1, shape2는 obj1, obj2가 가지는 field로 충돌 검사에 사용할 Shape
		// fix type이 아닌 auto를 쓰는 이유는 타입 조합을 유연하게 처리하기 위함. 

		return std::visit(
			[&](const auto& shape1, const auto& shape2)
			{
				return PhysicsMechanism::IsCollide(
					shape1,
					shape2,
					correction
				);
			},
			obj1.GetShape(), // obj1이 가지는 Shape를 가져옴
			obj2.GetShape()  // obj2이 가지는 Shape를 가져옴
		);
	}

	Vector3Float GetNormal(const ColliderObject& pushed, const ColliderObject& obstacle)
	{
		return std::visit(
			[&](const auto& shape1, const auto& shape2)
			{
				return PhysicsMechanism::GetNormal(
					shape1,
					shape2
				);
			},
			pushed.GetShape(), // obj1이 가지는 Shape를 가져옴
			obstacle.GetShape()  // obj2이 가지는 Shape를 가져옴
		);
	}
};
