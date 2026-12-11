#pragma once

#include <SFML/System/Vector2.hpp>
#include <cmath>

namespace XYZRoguelike
{
    namespace WeaponPose
    {
        // The game view has a negative height, so positive world Y appears upwards.
        // SFML's positive sprite rotation also points local +X toward positive world Y.
        inline float RotationDegrees(sf::Vector2f worldDirection)
        {
            return std::atan2(worldDirection.y, worldDirection.x) * 180.f / 3.14159265f;
        }

        // The forearm pivots at sprite pixel x=1; the fingers are at x=19.5.
        inline sf::Vector2f Hand(sf::Vector2f shoulder, sf::Vector2f worldDirection)
        {
            return shoulder + worldDirection * 18.5f;
        }

        constexpr float UprightSwordDegrees = 90.f;
    }
}
