#pragma once

#include <iostream>
#include <array>
#include "Scene.h"
#include "Player.h"
#include "Music.h"
#include "Floor.h"
#include "Wall.h"

using namespace XYZEngine;

namespace XYZRoguelike
{
	class DeveloperLevel : public Scene
	{
	public:
		static constexpr float TileSize = 64.f;
		static constexpr int Width = 34;
		static constexpr int Height = 24;
		void Start() override;
		void SetStage(int value) { stage = value; }
		void Restart() override;
		void Stop() override;
		Player* GetPlayer() const { return player.get(); }

		std::vector<std::unique_ptr<Wall>> walls;
		std::vector<std::unique_ptr<Floor>> floors;

	private:
		std::shared_ptr<Player> player;
		std::unique_ptr<Music> music;
		int stage = 0;

	};
}
