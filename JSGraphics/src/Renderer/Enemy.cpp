#include "Enemy.h"
#include "Core/Input.h"

#include <GLFW/glfw3.h>
#include <print>

namespace JSG {

	namespace Utils {

		static glm::vec3 CalculateVelocity(const glm::vec3& direction, float speed)
		{
			return direction * speed;
		}

		static glm::vec3 CalculateDisplacement(const glm::vec3& start, const glm::vec3& end)
		{
			return end - start;
		}

		static glm::vec3 CalculateDirection(float rotation)
		{
			return glm::normalize(glm::vec3(glm::cos(glm::radians(rotation)), glm::sin(glm::radians(rotation)), 0.0f ));
		}

		static float CalculateAngle(const glm::vec3& displacement)
		{
			return glm::degrees(glm::atan(displacement.y, displacement.x));
		}

		static float CalculateDotProduct(const glm::vec3& v1, const glm::vec3& v2)
		{
			return glm::dot(v1, v2);
		}

	}

	void Enemy::OnUpdate(float ts, const Player& player)
	{
		UpdateAI(player);
		ExecuteStateAction(ts, player);
	}

	void Enemy::UpdateAI(const Player& player)
	{
		UpdatePerception(player);
		DetermineEnemyState();
	}
	
	void Enemy::UpdatePerception(const Player& player)
	{
		const glm::vec3& playerPosition = player.GetPosition();
		const glm::vec3 displacement = Utils::CalculateDisplacement(m_Position, playerPosition);
		const glm::vec3 direction = glm::normalize(displacement);
		const float vectorLength = glm::length(displacement);
		const float dotProduct = Utils::CalculateDotProduct(m_ForwardDirection, direction);

		SetPerceptionData(direction, vectorLength, dotProduct);
	}
	
	void Enemy::SetPerceptionData( const glm::vec3& direction, float vectorLength, float dotProduct)
	{
		m_Perception.DirectionTarget = direction;
		m_Perception.DistanceToTarget = vectorLength;
		m_Perception.TargetWorldAngle = Utils::CalculateAngle(direction);
		m_Perception.TargetCosAngle = dotProduct;
	}

	void Enemy::DetermineEnemyState()
	{
		if (IsTargetInFOV())
		{
			m_CurrentState = EnemyState::Chase;
		}
		else
		{
			m_CurrentState = EnemyState::Idle;
		}
	}

	void Enemy::ExecuteStateAction(float ts, const Player& player)
	{
		switch (m_CurrentState)
		{
		case EnemyState::Idle:
			UpdateIdleState(ts);
			break;
		case EnemyState::Chase:
			HandleChase(ts, player);
			break;
		}
	}

	bool Enemy::IsTargetInFOV() const
	{ 
		return m_Perception.TargetCosAngle >= m_Vision.CosHalfAngle &&
			   m_Perception.DistanceToTarget <= m_Vision.Range;
	}

	void Enemy::HandleChase(float ts, const Player& player)
	{
		if (!IsCloseToTarget(player))
		{
			UpdateOrientation();
			UpdateMovement(ts);
		}
	}

	bool Enemy::IsCloseToTarget(const Player& player) const
	{
		return m_Perception.DistanceToTarget <= 1.25f;
	}

	void Enemy::UpdateOrientation()
	{
		m_Rotation = m_Perception.TargetWorldAngle;
		m_ForwardDirection = m_Perception.DirectionTarget;
	}

	void Enemy::UpdateMovement(float ts)
	{
		UpdatePosition(ts);
	}
	
	void Enemy::UpdatePosition(float ts)
	{
		const glm::vec3 velocity = Utils::CalculateVelocity(m_ForwardDirection, m_Speed);
		m_Position += velocity * ts;
	}

	void Enemy::UpdateIdleState(float ts)
	{
		m_Color = { 0.9f, 0.9f, 0.9f };
	}
}