#pragma once

#include <algorithm>
#include <string>
#include <vector>

namespace XYZRoguelike
{
    struct InventoryItem
    {
        enum class Kind { Sword, Bow, Potion } kind;
        std::string name;
        int quantity;
        bool equipped;
    };

    class Inventory
    {
    public:
        Inventory() { Reset(); }
        void Reset()
        {
            items = {
                { InventoryItem::Kind::Sword, "Sword", 1, true },
                { InventoryItem::Kind::Bow, "Bow", 1, false },
                { InventoryItem::Kind::Potion, "Health potion", 2, false }
            };
        }
        const std::vector<InventoryItem>& Items() const { return items; }
        int Count(InventoryItem::Kind kind) const
        {
            const auto* item = Find(kind);
            return item ? item->quantity : 0;
        }
        bool UsePotion(float health, float maxHealth)
        {
            auto* item = Find(InventoryItem::Kind::Potion);
            if (!item || item->quantity <= 0 || health >= maxHealth) return false;
            --item->quantity;
            return true;
        }
        void AddPotion(int amount)
        {
            if (auto* item = Find(InventoryItem::Kind::Potion))
                item->quantity += std::max(0, amount);
        }
        void Equip(InventoryItem::Kind kind)
        {
            if (kind == InventoryItem::Kind::Potion || Count(kind) <= 0) return;
            for (auto& item : items)
                item.equipped = item.kind == kind;
        }
    private:
        std::vector<InventoryItem> items;
        InventoryItem* Find(InventoryItem::Kind kind)
        {
            for (auto& item : items) if (item.kind == kind) return &item;
            return nullptr;
        }
        const InventoryItem* Find(InventoryItem::Kind kind) const
        {
            for (const auto& item : items) if (item.kind == kind) return &item;
            return nullptr;
        }
    };
}
