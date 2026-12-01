#pragma once

#include "card.hpp"

class BombCard : public Card {
  public:
	BombCard();
	~BombCard() override = default;

	[[nodiscard]] std::string GetTopText() const override;
	[[nodiscard]] std::string GetBottomText() const override;

	[[nodiscard]] int GetMaxCounterLength() const;
	[[nodiscard]] int GetCurrentCounterLenght() const;

	InteractionResult Interact(PlayerCard &player) override;
	InteractionResult AutoAction(PlayerCard &player) override;

	int damage;

	int counter;
	int turnsToExplosion;
};
