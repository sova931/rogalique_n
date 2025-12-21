#pragma once

#include "GameObject.h"
#include "Vector.h"

namespace XYZRoguelike
{
    class AI
    {
      public:
        AI(const XYZEngine::Vector2Df& position, XYZEngine::GameObject* player);
        ~AI();

        XYZEngine::GameObject* GetGameObject() const;

        // Новые методы для управления AI
        void SetSpeed(float speed);
        void UpdateTarget(XYZEngine::GameObject* newTarget);
        XYZEngine::Vector2Df GetCurrentPosition() const;

      private:
        XYZEngine::GameObject* gameObject;
        XYZEngine::GameObject* player;
    };
} 