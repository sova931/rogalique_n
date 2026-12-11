#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <iostream>
#include "CombatEncounter.h"
#include "DiplomaUI.h"
#include "DeveloperLevel.h"
#include "Engine.h"
#include "GameWorld.h"
#include "Inventory.h"
#include "MovementComponent.h"
#include "ResourceSystem.h"
#include "SpriteMovementAnimationComponent.h"
#include "SpriteRendererComponent.h"
#include "StatsComponent.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode(1280, 720), "Roguelike - Night Watch");
    window.setFramerateLimit(60);
    XYZEngine::RenderSystem::Instance()->SetMainWindow(&window);
    XYZEngine::Engine::Instance();
    auto* resources = XYZEngine::ResourceSystem::Instance();
    resources->LoadTextureMap("player", "Resources/TextureMaps/Warrior.png", {48, 63}, 9, false);
    resources->LoadTextureMap("level_floors", "Resources/TextureMaps/Floor.png", {16, 16}, 49, false);
    resources->LoadTextureMap("level_walls", "Resources/TextureMaps/Wall.png", {16, 16}, 48, false);

    DiplomaUI ui;
    if (!ui.Load()) { std::cerr << "Font missing. Run from XYZRoguelike directory.\n"; return 1; }
    XYZRoguelike::DeveloperLevel level;
    level.Start();
    XYZEngine::TransformComponent* transform = nullptr;
    XYZEngine::StatsComponent* stats = nullptr;
    XYZEngine::MovementComponent* movement = nullptr;
    XYZEngine::SpriteMovementAnimationComponent* animator = nullptr;
    XYZEngine::SpriteRendererComponent* renderer = nullptr;
    auto bindPlayer = [&]() {
        auto* player = level.GetPlayer()->GetGameObject();
        transform = player->GetComponent<XYZEngine::TransformComponent>();
        stats = player->GetComponent<XYZEngine::StatsComponent>();
        movement = player->GetComponent<XYZEngine::MovementComponent>();
        animator = player->GetComponent<XYZEngine::SpriteMovementAnimationComponent>();
        renderer = player->GetComponent<XYZEngine::SpriteRendererComponent>();
        return transform && stats && movement && animator && renderer;
    };
    if (!bindPlayer()) return 1;
    auto playerPosition = [&]() {
        const auto& p = transform->GetWorldPosition();
        return sf::Vector2f(p.x, p.y);
    };
    XYZRoguelike::CombatEncounter combat(playerPosition());
    XYZRoguelike::Inventory inventory;
    sf::Music soundtrack;
    if (soundtrack.openFromFile("Resources/Music/NightWatch.wav")) {
        soundtrack.setLoop(true); soundtrack.setVolume(34.f); soundtrack.play();
    }
    Screen screen = Screen::Playing;
    int stage = 0, totalDefeated = 0, rewardedWave = 0;
    float stamina = 100.f, noticeTime = 3.f;
    std::string notice = "Clear two waves to reveal the exit";
    const sf::Vector2f exitPosition(XYZRoguelike::DeveloperLevel::Width * 64.f - 190.f,
                                     XYZRoguelike::DeveloperLevel::Height * 64.f / 2.f);
    auto closeToExit = [&]() {
        const sf::Vector2f delta = playerPosition() - exitPosition;
        return std::sqrt(delta.x * delta.x + delta.y * delta.y) < 88.f;
    };
    auto loadStage = [&](int index, float retainedHealth) {
        level.Stop(); level.SetStage(index); level.Start();
        if (!bindPlayer()) { window.close(); return; }
        stats->SetCurrentHealth(retainedHealth);
        combat.Reset(playerPosition(), index);
        if (inventory.Items()[1].equipped) combat.SelectWeapon(XYZRoguelike::CombatEncounter::Weapon::Bow);
        rewardedWave = 0;
        screen = Screen::Playing;
    };
    auto useQuickSlot = [&](int slot) {
        if (slot == 1 || slot == 2) {
            const auto kind = slot == 1 ? XYZRoguelike::InventoryItem::Kind::Sword : XYZRoguelike::InventoryItem::Kind::Bow;
            inventory.Equip(kind);
            combat.SelectWeapon(slot == 1 ? XYZRoguelike::CombatEncounter::Weapon::Sword : XYZRoguelike::CombatEncounter::Weapon::Bow);
        } else if (slot == 3 && inventory.UsePotion(stats->GetCurrentHealth(), stats->GetMaxHealth())) {
            stats->Heal(35.f); notice = "Health restored"; noticeTime = 2.f;
        }
    };
    sf::Clock clock;
    while (window.isOpen()) {
        const float dt = std::min(clock.restart().asSeconds(), 0.05f);
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
            if (event.type == sf::Event::LostFocus && screen == Screen::Playing) screen = Screen::Paused;
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                if (screen == Screen::Playing || screen == Screen::Inventory)
                    useQuickSlot(ui.QuickActionAt({event.mouseButton.x, event.mouseButton.y}, window.getSize(), screen));
                continue;
            }
            if (event.type != sf::Event::KeyPressed) continue;
            const auto key = event.key.code;
            if (key == sf::Keyboard::R && (screen == Screen::Defeat || screen == Screen::Victory)) {
                stage = 0; totalDefeated = 0; inventory.Reset(); stamina = 100.f;
                loadStage(stage, 100.f);
                notice = "Clear two waves to reveal the exit"; noticeTime = 3.f;
                continue;
            }
            if (screen == Screen::Defeat || screen == Screen::Victory) continue;
            if (key == sf::Keyboard::Escape) {
                screen = screen == Screen::Playing ? Screen::Paused : Screen::Playing;
                continue;
            }
            if (key == sf::Keyboard::I) {
                screen = screen == Screen::Inventory ? Screen::Playing : Screen::Inventory;
                continue;
            }
            if (screen != Screen::Playing && screen != Screen::Inventory) continue;
            if (key == sf::Keyboard::Num1) useQuickSlot(1);
            if (key == sf::Keyboard::Num2) useQuickSlot(2);
            if (key == sf::Keyboard::H || key == sf::Keyboard::Num3) useQuickSlot(3);
            if (screen == Screen::Playing && key == sf::Keyboard::E && combat.IsCleared() && closeToExit()) {
                totalDefeated += combat.GetDefeated();
                if (stage == 2) screen = Screen::Victory;
                else {
                    ++stage;
                    const float remainingHealth = stats->GetCurrentHealth();
                    loadStage(stage, remainingHealth);
                    notice = "Area discovered: stage " + std::to_string(stage + 1);
                    noticeTime = 3.f;
                }
            }
        }
        if (!window.isOpen()) break;
        if (screen == Screen::Playing && stats->GetCurrentHealth() > 0.f) {
            const bool moving = sf::Keyboard::isKeyPressed(sf::Keyboard::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::A)
                || sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::D);
            const bool sprinting = moving && sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) && stamina > 0.f;
            stamina = std::max(0.f, std::min(100.f, stamina + (sprinting ? -25.f : 18.f) * dt));
            movement->SetSpeed(sprinting ? 345.f : 230.f);
            XYZEngine::GameWorld::Instance()->Update(dt);
            XYZEngine::GameWorld::Instance()->FixedUpdate(dt);
            const auto p = playerPosition();
            transform->SetWorldPosition(std::max(92.f, std::min(XYZRoguelike::DeveloperLevel::Width * 64.f - 92.f, p.x)),
                                        std::max(92.f, std::min(XYZRoguelike::DeveloperLevel::Height * 64.f - 92.f, p.y)));
            XYZEngine::GameWorld::Instance()->LateUpdate();
            const sf::Vector2f target = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            combat.SetPlayerPose(playerPosition(), target, animator->GetCurrentFrame());
            renderer->FlipX(combat.IsFacingLeft());
            const bool fieldClick = sf::Mouse::isButtonPressed(sf::Mouse::Left)
                && ui.QuickActionAt(sf::Mouse::getPosition(window), window.getSize(), screen) == 0;
            if (fieldClick || sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
                combat.Attack(playerPosition(), target);
            combat.Update(dt, playerPosition(), *stats);
            if (combat.GetWave() > rewardedWave && combat.GetEnemyCount() == 0) {
                rewardedWave = combat.GetWave();
                inventory.AddPotion(1);
                notice = "Wave cleared: +1 health potion"; noticeTime = 3.f;
            }
            if (stats->GetCurrentHealth() <= 0.f) screen = Screen::Defeat;
            noticeTime = std::max(0.f, noticeTime - dt);
        }
        if (screen != Screen::Playing) soundtrack.pause();
        else if (soundtrack.getStatus() == sf::SoundSource::Paused) soundtrack.play();
        window.clear(sf::Color(16, 20, 29));
        XYZEngine::GameWorld::Instance()->Render();
        combat.Draw(window);
        if (combat.IsCleared()) {
            sf::CircleShape portal(42.f); portal.setOrigin(42.f, 42.f); portal.setPosition(exitPosition);
            portal.setFillColor(sf::Color(35, 205, 184, 110)); portal.setOutlineColor(sf::Color(179, 246, 230));
            portal.setOutlineThickness(5.f); window.draw(portal);
        }
        UIModel model;
        model.health = stats->GetCurrentHealth(); model.maxHealth = stats->GetMaxHealth(); model.stamina = stamina;
        model.stage = stage; model.wave = combat.GetWave(); model.enemies = combat.GetEnemyCount();
        model.defeated = totalDefeated + combat.GetDefeated(); model.exitReady = combat.IsCleared();
        model.nearExit = combat.IsCleared() && closeToExit(); model.screen = screen;
        model.inventory = &inventory; model.notice = noticeTime > 0.f ? notice : "";
        model.player = playerPosition(); model.exit = exitPosition;
        for (const auto& enemy : combat.GetEnemyMarkers())
            model.hostiles.push_back({ enemy.position, enemy.health, enemy.maxHealth, enemy.type });
        ui.Draw(window, model);
        window.display();
    }
    soundtrack.stop(); level.Stop();
    return 0;
}
