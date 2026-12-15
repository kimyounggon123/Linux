#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "../Physics/Collision.hpp"
#include "../Physics/PhysicsData.hpp"
#include "../Utils/RotateTool.hpp"
#include "../Utils/GameConstants.hpp"

class GameObject
{
public:
	enum class Type
	{
		GroundObstacle,
		Player,
		Bullet,
	};

private:
    Type type;  
    uint32_t ID; 
    uint32_t worldID;

    bool isValid;

protected:
    Vector3Float prev_position;
    Vector3Float position;
    Vector3Float rotation; // Euler

    Vector3Float scale;

    Vector3Float inputVelocity; 
    Vector3Float physicsVelocity;
    Vector3Float velocity; // final 

    // physics
    ColliderObject physics;

public:
    GameObject(Type type);
    ~GameObject();

    virtual bool Initialize();
    virtual void Update(float fps);

    const Type GetType() const { return type; }

    void SetValid(bool turn) { isValid = turn; }
    bool IsValid() const { return isValid; }

    uint32_t GetObjectID() const { return ID; }
    void SetObjectID(const uint32_t ID) { this->ID = ID; }

    uint32_t GetWorldID() const { return worldID; }
    void ChangeWorld(const uint32_t worldID) { this->worldID = worldID; }

    // move util method
    const Vector3Float& GetPrevPosition() const { return prev_position; }
    const Vector3Float& GetPos() const { return position; }
    void SetPos(const Vector3Float& position) { this->position = position; physics.SetPos(position); }
    void Move(const Vector3Float& unit) { position += unit; physics.Move(unit); }
    bool IsMoved() { return prev_position == position; }

    // velocity methods
    void ResetVelocities();
    void SetInputVelocity(const Vector3Float& input) { inputVelocity = input; }
    void SetInputVelocityX(const float x) { inputVelocity.x = x; }
    void SetInputVelocityY(const float y) { inputVelocity.y = y; }
    void SetInputVelocityZ(const float z) { inputVelocity.z = z; }

    void SetPhysicsVelocity(const Vector3Float& input) { physicsVelocity = input; }
    void SetPhysicsVelocityX(const float x) { physicsVelocity.x = x; }
    void SetPhysicsVelocityY(const float y) { physicsVelocity.y = y; }
    void SetPhysicsVelocityZ(const float z) { physicsVelocity.z = z; }

    // rotate method
    const Vector3Float& GetRotation() const { return rotation; }
    void SetRotation(const Vector3Float& rotation)
    { 
        this->rotation = rotation;
        RotateTool::ResetRotation(this->rotation);
    }
    void Rotate(const Vector3Float& unit)
    {
        rotation += unit;
        RotateTool::ResetRotation(rotation);
    }

    const Vector3Float& GetScale() const { return scale; }
    void SetScale(const Vector3Float& scale) { this->scale = scale; }
    void Pull(const Vector3Float& unit) { scale += unit; }

    // physics
    const ColliderObject& GetCollide() const { return physics; }

    //template <typename T>
    //T* GetColliderShape() { return physics.GetShape<T>(); }
    void SetFlag(const ObjectFlags& flag) { physics.SetFlag(flag); }

    void MakeBoxCollider(const Box& box) { physics.SetShape(box); }
    void MakeBoxCollider(const Vector3Float& center, const Vector3Float& rotate, const Vector3Float& halfLength) { physics.SetShape(Box{center, rotate, halfLength}); }

    void MakeSphereCollider(const Sphere& sphere) { physics.SetShape(sphere); }
    void MakeSphereCollider(const Vector3Float& center, const Vector3Float& rotate, float radius) { physics.SetShape(Sphere{ center, rotate, radius }); }

    virtual void CollideProcess(GameObject* obj);
};

#endif