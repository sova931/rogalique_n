#include "DeveloperLevel.h"
#include "Wall.h"

using namespace XYZEngine;

namespace XYZRoguelike
{
	void DeveloperLevel::Start()
	{
		const int width = Width;
		const int height = Height;

		for (int y = 0; y < height + 1; y++)
		{
			for (int x = 0; x < width + 1; x++)
			{
				//if not wall place
				if (x != 0 && x != width && y != 0 && y != height)
				{
						const int variant = (x * 7 + y * 11 + stage * 3) % 13 == 0 ? 8 : (stage == 0 ? 0 : (stage == 1 ? 2 : 4));
						floors.push_back(std::make_unique<Floor>(XYZEngine::Vector2Df{ x * TileSize, y * TileSize }, variant));
				}

				//if left-bottom corner
				if (x == 0 && y == 0)
				{
						walls.push_back(std::make_unique<Wall>(XYZEngine::Vector2Df{ x * TileSize, y * TileSize }, 25));
				}

				//if right-bottom corner
				if (x == width && y == 0)
				{
						walls.push_back(std::make_unique<Wall>(XYZEngine::Vector2Df{ x * TileSize, y * TileSize }, 27));
				}

				//if left-top corner
				if (x == 0 && y == height)
				{
						walls.push_back(std::make_unique<Wall>(XYZEngine::Vector2Df{ x * TileSize, y * TileSize }, 1));
				}

				//if right-top corner
				if (x == width && y == height)
				{
						walls.push_back(std::make_unique<Wall>(XYZEngine::Vector2Df{ x * TileSize, y * TileSize }, 3));
				}

				//if left (not corner)
				if (x == 0 && y != height && y != 0)
				{
						floors.push_back(std::make_unique<Floor>(XYZEngine::Vector2Df{ x * TileSize, y * TileSize }, 18));
						walls.push_back(std::make_unique<Wall>(XYZEngine::Vector2Df{ x * TileSize, y * TileSize }, 12));
				}

				//if right (not corner)
				if (x == width && y != height && y != 0)
				{
						floors.push_back(std::make_unique<Floor>(XYZEngine::Vector2Df{ x * TileSize, y * TileSize }, 19));
						walls.push_back(std::make_unique<Wall>(XYZEngine::Vector2Df{ x * TileSize, y * TileSize }, 12));
				}

				//if bottom (not corner)
				if (y == 0 && x != width && x != 0)
				{
						walls.push_back(std::make_unique<Wall>(XYZEngine::Vector2Df{ x * TileSize, y * TileSize }, 38));
				}

				//if top (not corner)
				if (y == height && x != width && x != 0)
				{
						walls.push_back(std::make_unique<Wall>(XYZEngine::Vector2Df{ x * TileSize, y * TileSize }, 38));
				}
			}
		}

		player = std::make_shared<Player>(XYZEngine::Vector2Df{ width / 2.f * TileSize, height / 2.f * TileSize });
	}
	void DeveloperLevel::Restart()
	{
		Stop();
		Start();
	}
	void DeveloperLevel::Stop()
	{
		GameWorld::Instance()->Clear();
		walls.clear();
		floors.clear();
		player.reset();
		music.reset();
	}
}
