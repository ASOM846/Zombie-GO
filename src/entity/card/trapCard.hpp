#pragma once

#include "card.hpp"

class TrapCard : public Card {
  public:
	TrapCard();
	~TrapCard() override = default;

	[[nodiscard]] std::string GetTopText() const override;
	[[nodiscard]] std::string GetBottomText() const override;

	InteractionResult Interact(PlayerCard &player) override;

	int attack;
};
