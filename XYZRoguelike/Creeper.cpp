#include "Creeper.h"
#include "GameSettings.h"
#include "Vector.h"
#include <cmath>

namespace XYZRoguelike
{
    // Implementation of Creeper using XYZEngine AI
    Creeper::Creeper(const sf::Vector2f& position, XYZEngine::GameObject* playerTarget)
        : m_speed(100.0f), m_health(100), m_damage(10)
    {
        // Create visual representation
        m_shape.setRadius(20.0f);
        m_shape.setFillColor(sf::Color::Green);
        m_shape.setOutlineColor(sf::Color::White);
        m_shape.setOutlineThickness(2.0f);
        m_shape.setPosition(position);

        // Initialize AI system
        InitializeAI(position, playerTarget);
    }

    Creeper::~Creeper()
    {
        // AI object will be managed by XYZEngine's GameWorld
    }

    void Creeper::InitializeAI(const sf::Vector2f& position, XYZEngine::GameObject* playerTarget)
    {
        // Convert sf::Vector2f to XYZEngine::Vector2Df
        XYZEngine::Vector2Df enginePosition(position.x, position.y);

        // Create AI instance
        m_ai = std::make_unique<AI>(enginePosition, playerTarget);
        m_isInitialized = (m_ai != nullptr && m_ai->GetGameObject() != nullptr);
    }

    void Creeper::Update(float timeDelta)
    {
        if (!m_isInitialized)
            return;

        // Update visual position based on AI GameObject's position
        if (auto aiGameObject = GetAIGameObject())
        {
            auto transform = aiGameObject->GetComponent<XYZEngine::TransformComponent>();
            if (transform)
            {
                auto pos = transform->GetWorldPosition();
                m_shape.setPosition(pos.x, pos.y);
            }
        }

        // Handle movement and boundary checks
        HandleMovement(timeDelta);
    }

    void Creeper::Draw(sf::RenderWindow& window)
    {
        window.draw(m_shape);
    }

    sf::FloatRect Creeper::GetRect() const
    {
        return m_shape.getGlobalBounds();
    }

    bool Creeper::CheckCollision(const std::shared_ptr<Ball>& ball)
    {
        if (!ball || !m_isInitialized)
            return false;

        sf::FloatRect creeperBounds = GetRect();
        sf::FloatRect ballBounds = ball->GetRect();

        return creeperBounds.intersects(ballBounds);
    }

    void Creeper::SetTarget(const std::shared_ptr<GameObject>& target)
    {
        m_target = target;

        // Note: AI target is set during construction
        // If we need to change target dynamically, we'll need to extend AI class
    }

    void Creeper::Configure(float speed, int health, int damage)
    {
        m_speed = speed;
        m_health = health;
        m_damage = damage;

        // Update AI speed if needed
        if (m_isInitialized && GetAIGameObject())
        {
            // We would need to get FollowComponent and update speed
            // This requires extending the AI class or adding method to update speed
        }
    }

    sf::Vector2f Creeper::GetPosition() const
    {
        return m_shape.getPosition();
    }

    void Creeper::SetPosition(const sf::Vector2f& position)
    {
        m_shape.setPosition(position);

        if (m_isInitialized && GetAIGameObject())
        {
            auto transform = GetAIGameObject()->GetComponent<XYZEngine::TransformComponent>();
            if (transform)
            {
                transform->SetWorldPosition(XYZEngine::Vector2Df(position.x, position.y));
            }
        }
    }

    void Creeper::TakeDamage(int damage)
    {
        m_health -= damage;
        if (m_health < 0)
            m_health = 0;

        // Damage effect - change color to red
        m_shape.setFillColor(sf::Color::Red);
        // Here you can add a timer to reset the color
    }

    XYZEngine::GameObject* Creeper::GetAIGameObject() const
    {
        return m_ai ? m_ai->GetGameObject() : nullptr;
    }

    void Creeper::HandleMovement(float timeDelta)
    {
        if (!m_isInitialized)
            return;

        // Get current position
        sf::Vector2f currentPos = GetPosition();
        float radius = m_shape.getRadius();

        // Check screen boundaries
        if (currentPos.x < 0 || currentPos.x > SETTINGS.SCREEN_WIDTH - radius * 2)
        {
            // Handle boundary collision
            // We could add logic to make AI avoid boundaries
        }
        if (currentPos.y < 0 || currentPos.y > SETTINGS.SCREEN_HEIGHT - radius * 2)
        {
            // Handle boundary collision
        }
    }
} 