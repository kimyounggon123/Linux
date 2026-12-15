#include "RotateTool.hpp"


namespace RotateTool
{
	float NormalizeAngle(float angle)
	{
		//angle = std::fmod(angle, 360.0f);
		//return angle < 0.0f ? angle + 360.0f : angle;

		if (angle >= 360.0f) angle -= 360.0f;
		else if (angle < 0.0f) angle += 360.0f;
		return angle;
	}

	void ResetRotation(Vector3Float& rot)
	{
		rot.x = NormalizeAngle(rot.x);
		rot.y = NormalizeAngle(rot.y);
		rot.z = NormalizeAngle(rot.z);
	}
};
