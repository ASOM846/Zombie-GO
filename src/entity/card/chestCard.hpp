#pragma once

#include "card.hpp"

class ChestCard : public Card {
  public:
	ChestCard();
	~ChestCard() override = default;

	[[nodiscard]] std::string GetTopText() const override;
	[[nodiscard]] std::string GetBottomText() const override;

	InteractionResult Interact(PlayerCard &player) override;
};
