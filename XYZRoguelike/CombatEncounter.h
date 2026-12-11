#pragma once

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <random>
#include <vector>
#include "DeveloperLevel.h"
#include "StatsComponent.h"
#include "WeaponPose.h"

// First playable combat encounter. Coordinates are in the engine's upward-Y world.
namespace XYZRoguelike
{
    class CombatEncounter
    {
    public:
        enum class Weapon { Sword, Bow };

        explicit CombatEncounter(sf::Vector2f start) : rng(std::random_device{}())
        {
            raiderTexture.loadFromFile("Resources/Textures/raider_pixel.png");
            scoutTexture.loadFromFile("Resources/Textures/scout_pixel.png");
            swordTexture.loadFromFile("Resources/Textures/sword_pixel.png");
            bowTexture.loadFromFile("Resources/Textures/bow_pixel.png");
            armTexture.loadFromFile("Resources/Textures/warrior_arm_pixel.png");
            Reset(start);
        }

        void Reset(sf::Vector2f start, int stageIndex = 0)
        {
            enemies.clear(); arrows.clear(); hostileShots.clear();
            wave = 0; defeated = 0; stage = stageIndex; weapon = Weapon::Sword;
            cooldown = 0.f; nextWave = 0.3f; swing = 0.f; bowRecoil = 0.f; elapsed = 0.f;
            aim = { 1.f, 0.f }; lastPlayer = start;
            animationFrame = 0; facingLeft = false;
        }

        void SelectWeapon(Weapon value) { weapon = value; swing = 0.f; bowRecoil = 0.f; }
        Weapon GetWeapon() const { return weapon; }
        int GetWave() const { return wave; }
        int GetDefeated() const { return defeated; }
        int GetEnemyCount() const { return static_cast<int>(enemies.size()); }
        struct EnemyMarker { sf::Vector2f position; float health, maxHealth; int type; };
        std::vector<EnemyMarker> GetEnemyMarkers() const
        {
            std::vector<EnemyMarker> markers;
            markers.reserve(enemies.size());
            for (const auto& enemy : enemies)
                markers.push_back({ enemy.position, enemy.health, enemy.maxHealth, enemy.type });
            return markers;
        }
        bool IsCleared() const { return wave >= WavesPerStage && enemies.empty() && nextWave <= 0.f; }
        static constexpr int WavesPerStage = 2;
        bool IsFacingLeft() const { return facingLeft; }

        void SetPlayerPose(sf::Vector2f player, sf::Vector2f target, int frame)
        {
            lastPlayer = player;
            aim = Direction(player, target);
            animationFrame = frame;
            if (std::abs(aim.x) > 0.1f) facingLeft = aim.x < 0.f;
        }

        void Attack(sf::Vector2f player, sf::Vector2f target)
        {
            if (cooldown > 0.f) return;
            SetPlayerPose(player, target, animationFrame);
            if (weapon == Weapon::Bow)
            {
                bowRecoil = 0.12f;
                arrows.push_back({ WeaponGrip() + aim * 19.f, aim * 570.f, 1.7f });
                cooldown = 0.43f;
            }
            else
            {
                cooldown = 0.38f;
                swing = 0.17f;
                for (auto& enemy : enemies)
                {
                    const sf::Vector2f delta = enemy.position - player;
                    if (Length(delta) < 82.f && Dot(Direction(player, enemy.position), aim) > 0.25f)
                        enemy.health -= 28.f;
                }
                RemoveDead();
            }
        }

        void Update(float dt, sf::Vector2f player, XYZEngine::StatsComponent& stats)
        {
            elapsed += dt;
            lastPlayer = player;
            cooldown = std::max(0.f, cooldown - dt);
            swing = std::max(0.f, swing - dt);
            bowRecoil = std::max(0.f, bowRecoil - dt);
            for (auto& enemy : enemies)
            {
                if (enemy.health <= 0.f) continue;
                enemy.attackTimer -= dt;
                const sf::Vector2f delta = player - enemy.position;
                const float distance = Length(delta);
                const sf::Vector2f direction = Direction(enemy.position, player);
                if (enemy.type == 0) // Fast melee attacker.
                {
                    if (distance > 30.f) enemy.position += direction * (95.f + 5.f * wave) * dt;
                    if (distance < 38.f && enemy.attackTimer <= 0.f)
                    {
                        stats.TakeDamage(9.f);
                        enemy.attackTimer = 0.85f;
                    }
                }
                else // Ranged scout keeps its distance and fires a visible bolt.
                {
                    if (distance > 255.f) enemy.position += direction * 67.f * dt;
                    if (distance < 170.f) enemy.position -= direction * 54.f * dt;
                    if (distance < 510.f && enemy.attackTimer <= 0.f)
                    {
                        hostileShots.push_back({ enemy.position, direction * 220.f, 3.1f });
                        enemy.attackTimer = 2.0f;
                    }
                }
                enemy.position.x = std::max(88.f, std::min(DeveloperLevel::Width * DeveloperLevel::TileSize - 88.f, enemy.position.x));
                enemy.position.y = std::max(88.f, std::min(DeveloperLevel::Height * DeveloperLevel::TileSize - 88.f, enemy.position.y));
            }
            for (auto& arrow : arrows)
            {
                arrow.position += arrow.velocity * dt;
                arrow.life -= dt;
                for (auto& enemy : enemies)
                {
                    if (arrow.life > 0.f && Length(enemy.position - arrow.position) < 25.f)
                    {
                        enemy.health -= 23.f;
                        arrow.life = 0.f;
                    }
                }
            }
            for (auto& bolt : hostileShots)
            {
                bolt.position += bolt.velocity * dt;
                bolt.life -= dt;
                if (bolt.life > 0.f && Length(player - bolt.position) < 23.f)
                {
                    stats.TakeDamage(7.f);
                    bolt.life = 0.f;
                }
            }
            RemoveDead();
            auto expired = [](const Projectile& p) { return p.life <= 0.f; };
            arrows.erase(std::remove_if(arrows.begin(), arrows.end(), expired), arrows.end());
            hostileShots.erase(std::remove_if(hostileShots.begin(), hostileShots.end(), expired), hostileShots.end());
            if (enemies.empty())
            {
                nextWave -= dt;
                if (nextWave <= 0.f && wave < WavesPerStage) SpawnWave(player);
            }
        }

        void Draw(sf::RenderWindow& window) const
        {
            for (const auto& enemy : enemies)
            {
                sf::CircleShape shadow(18.f);
                shadow.setOrigin(18.f, 18.f); shadow.setScale(1.f, 0.25f);
                shadow.setPosition(enemy.position + sf::Vector2f(0.f, -22.f));
                shadow.setFillColor(sf::Color(0, 0, 0, 115)); window.draw(shadow);
                const sf::Texture& tex = enemy.type == 0 ? raiderTexture : scoutTexture;
                if (tex.getSize().x != 0)
                {
                    sf::Sprite sprite(tex);
                    const int frame = static_cast<int>(elapsed * 7.f + enemy.position.x) % 4;
                    sprite.setTextureRect({ frame * 48, 0, 48, 63 });
                    sprite.setOrigin(24.f, 31.5f);
                    sprite.setScale(1.f, -1.f);
                    sprite.setPosition(enemy.position);
                    window.draw(sprite);
                }
                else
                {
                    sf::CircleShape fallback(18.f);
                    fallback.setOrigin(18.f, 18.f); fallback.setPosition(enemy.position);
                    fallback.setFillColor(enemy.type == 0 ? sf::Color(134, 53, 72) : sf::Color(66, 82, 112));
                    window.draw(fallback);
                }
                sf::RectangleShape back({ 40.f, 4.f }); back.setPosition(enemy.position + sf::Vector2f(-20.f, 36.f));
                back.setFillColor(sf::Color(24, 25, 33)); window.draw(back);
                back.setSize({ 40.f * std::max(0.f, enemy.health / enemy.maxHealth), 4.f });
                back.setFillColor(sf::Color(203, 66, 76)); window.draw(back);
            }
            for (const auto& arrow : arrows) DrawProjectile(window, arrow, sf::Color(244, 193, 99));
            for (const auto& bolt : hostileShots) DrawProjectile(window, bolt, sf::Color(93, 212, 241));
            DrawEquippedWeapon(window);
            if (swing > 0.f)
            {
                sf::VertexArray arc(sf::LineStrip, 9);
                const float a = std::atan2(aim.y, aim.x);
                for (int i = 0; i < 9; ++i)
                {
                    const float theta = a - 0.9f + i * 0.225f;
                    arc[i].position = lastPlayer + sf::Vector2f(std::cos(theta) * 76.f, std::sin(theta) * 76.f);
                    arc[i].color = sf::Color(248, 222, 174, 205);
                }
                window.draw(arc);
            }
        }

    private:
        struct Enemy { sf::Vector2f position; int type; float health; float maxHealth; float attackTimer; };
        struct Projectile { sf::Vector2f position; sf::Vector2f velocity; float life; };
        std::vector<Enemy> enemies;
        std::vector<Projectile> arrows, hostileShots;
        sf::Texture raiderTexture, scoutTexture, swordTexture, bowTexture, armTexture;
        std::mt19937 rng;
        Weapon weapon = Weapon::Sword;
        sf::Vector2f aim{ 1.f, 0.f }, lastPlayer;
        int animationFrame = 0;
        bool facingLeft = false;
        float cooldown = 0.f, nextWave = 0.f, swing = 0.f, bowRecoil = 0.f, elapsed = 0.f;
        int wave = 0, defeated = 0, stage = 0;

        static float Dot(sf::Vector2f a, sf::Vector2f b) { return a.x * b.x + a.y * b.y; }
        static float Length(sf::Vector2f v) { return std::sqrt(Dot(v, v)); }
        static sf::Vector2f Direction(sf::Vector2f from, sf::Vector2f to)
        {
            const sf::Vector2f delta = to - from;
            const float length = Length(delta);
            return length > 0.001f ? delta / length : sf::Vector2f(1.f, 0.f);
        }
        static void DrawProjectile(sf::RenderWindow& window, const Projectile& p, sf::Color color)
        {
            const sf::Vector2f d = Direction({ 0.f, 0.f }, p.velocity);
            const sf::Vector2f perp(-d.y, d.x);
            sf::Vertex shaft[] = {
                sf::Vertex(p.position - d * 15.f, sf::Color(106, 68, 43)),
                sf::Vertex(p.position + d * 7.f, color)
            };
            window.draw(shaft, 2, sf::Lines);
            sf::ConvexShape point(3);
            point.setPoint(0, p.position + d * 14.f);
            point.setPoint(1, p.position + d * 4.f + perp * 3.f);
            point.setPoint(2, p.position + d * 4.f - perp * 3.f);
            point.setFillColor(color); window.draw(point);
        }
        sf::Vector2f Shoulder() const
        {
            const float step = (animationFrame % 4 == 1 || animationFrame % 4 == 3) ? 1.f : 0.f;
            // The sprite's visible shoulder is near x +/-8 and y +5 relative to its centre.
            return lastPlayer + sf::Vector2f(facingLeft ? -8.f : 8.f, 5.f + step);
        }
        sf::Vector2f PoseDirection() const
        {
            // Lowered arm brings the fingers beside the torso in the ready stance.
            // Mouse aiming moves the arm only while an attack is active.
            if (weapon == Weapon::Sword && swing <= 0.f)
                return { facingLeft ? -0.55f : 0.55f, -std::sqrt(1.f - 0.55f * 0.55f) };
            float offset = 0.f;
            if (weapon == Weapon::Sword && swing > 0.f)
                offset = -0.65f + (1.f - swing / 0.17f) * 1.30f;
            else if (weapon == Weapon::Bow && bowRecoil > 0.f)
                offset = 0.10f * std::sin((1.f - bowRecoil / 0.12f) * 3.14159265f);
            const float c = std::cos(offset), s = std::sin(offset);
            return { aim.x * c - aim.y * s, aim.x * s + aim.y * c };
        }
        // Pixels 19-20 are the exposed fingers; the arm sprite pivots at pixel 1.
        // Both the hand and the sword's handle use this same world-space anchor.
        sf::Vector2f Hand() const { return WeaponPose::Hand(Shoulder(), PoseDirection()); }
        sf::Vector2f WeaponGrip() const { return Hand(); }
        void DrawEquippedWeapon(sf::RenderWindow& window) const
        {
            const sf::Vector2f direction = PoseDirection();
            const float armRotation = WeaponPose::RotationDegrees(direction);
            if (weapon == Weapon::Sword)
            {
                if (swordTexture.getSize().x != 0)
                {
                    sf::Sprite sword(swordTexture);
                    // Pixel 13 is on the grip beside the guard. Fingers cover it.
                    sword.setOrigin(13.f, 8.f);
                    sword.setScale(1.f, -1.f);
                    sword.setPosition(Hand());
                    // The blade points straight up at rest, while the forearm stays
                    // lowered. During a swing both rotate around the same hand.
                    sword.setRotation(swing > 0.f ? armRotation : WeaponPose::UprightSwordDegrees);
                    window.draw(sword);
                }
            }
            else
            {
                if (bowTexture.getSize().x != 0)
                {
                    sf::Sprite bow(bowTexture);
                    bow.setOrigin(24.f, 23.f);
                    bow.setScale(1.f, -1.f);
                    bow.setPosition(Hand());
                    bow.setRotation(armRotation);
                    window.draw(bow);
                }
            }
            // Forearm is rendered last: fingers cover the weapon's grip.
            if (armTexture.getSize().x != 0)
            {
                sf::Sprite arm(armTexture);
                arm.setOrigin(1.f, 6.f);
                arm.setScale(1.f, -1.f);
                arm.setPosition(Shoulder());
                arm.setRotation(armRotation);
                window.draw(arm);
            }
        }
        void RemoveDead()
        {
            const auto count = enemies.size();
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](const Enemy& e) { return e.health <= 0.f; }), enemies.end());
            defeated += static_cast<int>(count - enemies.size());
            if (count != 0 && enemies.empty()) nextWave = 2.2f;
        }
        void SpawnWave(sf::Vector2f player)
        {
            ++wave;
            std::uniform_real_distribution<float> angle(0.f, 6.2831853f);
            std::uniform_real_distribution<float> distance(205.f, 315.f);
            for (int i = 0; i < std::min(2 + wave + stage, 7); ++i)
            {
                const float a = angle(rng), r = distance(rng);
                sf::Vector2f pos = player + sf::Vector2f(std::cos(a) * r, std::sin(a) * r);
                pos.x = std::max(100.f, std::min(DeveloperLevel::Width * DeveloperLevel::TileSize - 100.f, pos.x));
                pos.y = std::max(100.f, std::min(DeveloperLevel::Height * DeveloperLevel::TileSize - 100.f, pos.y));
                const int type = (i + stage) % 3 == 2 ? 1 : 0;
                const float hp = type == 0 ? 37.f + wave * 3.f + stage * 6.f : 48.f + wave * 4.f + stage * 8.f;
                enemies.push_back({ pos, type, hp, hp, type == 0 ? 0.3f : 1.2f });
            }
            nextWave = 2.2f;
        }
    };
}
