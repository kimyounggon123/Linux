#include "GameObject.hpp"

GameObject::GameObject(Type type):
	type(type), ID(0), worldID(0), isValid(true), 
	prev_position{ 0.0f, 0.0f, 0.0f }, position{ 0.0f, 0.0f, 0.0f }, rotation{ 0.0f, 0.0f, 0.0f }, scale{ 1.0f, 1.0f, 1.0f },
	inputVelocity{ 0.0f, 0.0f, 0.0f }, physicsVelocity {0.0f, 0.0f, 0.0f}, velocity{ 0.0f, 0.0f, 0.0f },
	physics(ColliderObject::Type::Box)
{}

GameObject::~GameObject() {}

bool GameObject::Initialize()
{
    return true;
}

void GameObject::ResetVelocities()
{
	inputVelocity = Vector3Float::Zero();
	physicsVelocity = Vector3Float::Zero();//{ 0.0f, physicsVelocity.y, 0.0f };

    
}

void GameObject::Update(float fps)
{
    if (physics.GetFlag().isKinematic)
    {
        return;
    }

    // 중력
    if (physics.GetFlag().useGravity)
    {
        if (physicsVelocity.y < -Gravity::TERMINAL_VELOCITY) physicsVelocity.y = -Gravity::TERMINAL_VELOCITY;
        else physicsVelocity.y -= Gravity::accellation;
    }

    velocity = inputVelocity + physicsVelocity; // 최종 속도를 결정.
    prev_position = position; // 이전 좌표를 기억
    Move(velocity * fps); 	// 프레임마다 pos 값을 속도에 맞춰 이동.
}

void GameObject::CollideProcess(GameObject* obj)
{
    if (obj == nullptr) return;
    if (obj->GetType() == Type::GroundObstacle)
    {
        Vector3Float normal = Collision::GetNormal(physics, obj->GetCollide());
        float intoWall = Vector3Util::Dot(inputVelocity, normal);
        if (intoWall < 0.0f)
        {
            // 벽 안으로 들어가는 속도 성분만 제거 -> 벽면을 따라 미끄러지거나 멈춤
            Vector3Float cancel = normal * intoWall; // intoWall < 0 이므로 cancel은 벽 안쪽 방향
            velocity -= cancel;
            physicsVelocity -= cancel; // 외부/물리 속도 쪽에도 함께 반영할 경우
        }

    }   
}