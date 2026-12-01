#pragma once

#include <deque>
#include <memory>
#include <queue>
#include <raylib.h>
#include <vector>

#include "../entity/card/card.hpp"
#include "../entity/card/playerCard.hpp"
#include "../graphics/screenShake.hpp"
#include "../textureManager.hpp"

struct BoardActionResult {
	bool turnConsumed{false};
	GameEvent event{GameEvent::NONE};
};

class Board {
  public:
	void Init();
	void Reset();

	void Update(ScreenShake &ss);
	void OnActionUpdate(ScreenShake &ss);
	void RemoveDeadEntities();
	void UpdateHighlights(std::shared_ptr<Pickable> selectedPickable);
	void Render(TextureManager &tm);

	BoardActionResult HandleSwipe(Vector2 direction);

	void SpawnCard(const std::shared_ptr<Card> &cardToSpawn);
	void AdvanceRoom();

	std::shared_ptr<PlayerCard> GetPlayer();

	std::shared_ptr<Card> GetCellAtPosition(Vector2 posistion);

	Rectangle const &GetTouchRec() { return touchRec; }
	int const &GetSpacing() { return spacing; }

	void RecalculateDrawindVariables(int bottomButtonsHeight);

  private:
	void RenderCell();

	Vector2 GetPlayerPos();

	Vector2 GetRandomBoardDimentions();

	std::shared_ptr<Card> GetCardToSpawn();
	std::shared_ptr<Card> GetRandomCard();

	std::vector<std::vector<std::shared_ptr<Card>>> board;

	std::deque<std::shared_ptr<Card>> cardsSpawnQueue;

	Rectangle touchRec{};

	static constexpr int maxBoardWidth{4};
	static constexpr int maxBoardHeight{4};

	static constexpr int minBoardWidth{2};
	static constexpr int minBoardHeight{2};

	int boardY = 3;
	int boardX = 3;

	int maxCellWidth;

	const int spacing = 15;

	Vector2 minOffset{0, 100};
	Vector2 boardOffset{};
};
