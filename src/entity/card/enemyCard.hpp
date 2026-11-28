#pragma once

#include "card.hpp"

class EnemyCard : public Card {
  public:
	EnemyCard();
	~EnemyCard() override = default;

	[[nodiscard]] std::string GetTopText() const override;
	[[nodiscard]] std::string GetBottomText() const override;

	InteractionResult Interact(PlayerCard &player) override;
	InteractionResult AutoAction(PlayerCard &player) override;

	Color color;
};
