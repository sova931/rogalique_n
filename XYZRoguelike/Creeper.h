#pragma once

#include "AI.h"
#include "Ball.h"
#include "Collidable.h"
#include "GameObject.h"
#include <memory>

namespace XYZRoguelike
{
    /// <summary>
    /// Creeper class - enemy character that chases the player
    /// Uses XYZEngine's AI system for movement
    /// </summary>
    class Creeper : public GameObject, public Collidable
    {
      public:
        Creeper(const sf::Vector2f& position, XYZEngine::GameObject* playerTarget = nullptr);
        ~Creeper();

        void Update(float timeDelta) override;
        void Draw(sf::RenderWindow& window) override;
        sf::FloatRect GetRect() const override;
        bool CheckCollision(const std::shared_ptr<Ball>& ball) override;

        void SetTarget(const std::shared_ptr<GameObject>& target);
        void Configure(float speed, int health, int damage);

        sf::Vector2f GetPosition() const override;
        void SetPosition(const sf::Vector2f& position) override;

        bool IsDead() const
        {
            return m_health <= 0;
        }
        void TakeDamage(int damage);

        // Getters for stats
        int GetHealth() const
        {
            return m_health;
        }
        int GetDamage() const
        {
            return m_damage;
        }
        float GetSpeed() const
        {
            return m_speed;
        }

        // Get the underlying AI GameObject
        XYZEngine::GameObject* GetAIGameObject() const;

      private:
        std::unique_ptr<AI> m_ai;           // Uses XYZEngine AI system
        std::weak_ptr<GameObject> m_target; // Target for collision detection
        sf::CircleShape m_shape;            // Visual representation
        float m_speed;
        int m_health;
        int m_damage;
        bool m_isInitialized = false;

        void HandleMovement(float timeDelta);
        void InitializeAI(const sf::Vector2f& position, XYZEngine::GameObject* playerTarget);
    };
} // namespace XYZRoguelike