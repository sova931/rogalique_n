#include "WeaponPose.h"
#include <cassert>
#include <cmath>

namespace
{
    bool Close(float a, float b) { return std::abs(a - b) < 0.001f; }
    void CheckHand(sf::Vector2f direction)
    {
        const sf::Vector2f shoulder(100.f, 100.f);
        const sf::Vector2f hand = XYZRoguelike::WeaponPose::Hand(shoulder, direction);
        const float radians = XYZRoguelike::WeaponPose::RotationDegrees(direction) * 3.14159265f / 180.f;
        // Transforming the arm sprite's finger pixel (x=19.5, origin x=1)
        // must land on the same anchor used for the weapon's handle.
        assert(Close(hand.x, shoulder.x + std::cos(radians) * 18.5f));
        assert(Close(hand.y, shoulder.y + std::sin(radians) * 18.5f));
    }
}

int main()
{
    using namespace XYZRoguelike::WeaponPose;
    assert(Close(RotationDegrees({1.f, 0.f}), 0.f));
    assert(Close(RotationDegrees({0.f, 1.f}), 90.f)); // blade up in the flipped game view
    assert(Close(RotationDegrees({0.f, -1.f}), -90.f));
    assert(Close(UprightSwordDegrees, RotationDegrees({0.f, 1.f})));
    const sf::Vector2f loweredArm(0.55f, -std::sqrt(1.f - 0.55f * 0.55f));
    assert(Hand({0.f, 0.f}, loweredArm).y < 0.f); // hand is below shoulder on screen
    CheckHand({1.f, 0.f}); CheckHand({0.f, 1.f});
    CheckHand({-1.f, 0.f}); CheckHand({0.f, -1.f});
    CheckHand(loweredArm); CheckHand({-loweredArm.x, loweredArm.y});
}
