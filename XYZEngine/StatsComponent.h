#pragma once
#include <algorithm>
#include "Component.h"
#include "Logger.h"

namespace XYZEngine
{
	class StatsComponent : public Component
	{

	public:
		void Update(float) override {}
		void Render() override {}
		StatsComponent(GameObject* gameObject, float health, float armor)
			: Component(gameObject), maxHealth(health), currentHealth(health), armor(armor)
		{
		}


		float GetCurrentHealth() const { return currentHealth; }
		float GetMaxHealth() const { return maxHealth; }
		float GetArmor() const { return armor; }
		void SetCurrentHealth(float value) { currentHealth = std::max(0.f, std::min(maxHealth, value)); }

		void TakeDamage(float damage)
		{
			damage -= armor;

			if (damage < 0)
			{
				damage = 0;
			}

			armor -= 1;

			if (armor < 0)
			{
				armor = 0;
				LOG_INFO("The armor was broken");
			}


			currentHealth -= damage;

			if (currentHealth < 0)
			{
				currentHealth = 0;
			}
			LOG_INFO("Healed" + std::to_string(damage) + "damage,current health" + std::to_string(currentHealth));
		}

		void Heal(float amount)
		{
			currentHealth += amount;
			if (currentHealth > maxHealth)
			{
				currentHealth = maxHealth;
			}

			LOG_INFO("Healed" + std::to_string(amount) + "damage,current health" + std::to_string(currentHealth));
		}

	private:
		float maxHealth;
		float currentHealth;
		float armor;

	};


}

