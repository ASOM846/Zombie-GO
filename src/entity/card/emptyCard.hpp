#pragma once

#include "card.hpp"

class EmptyCard : public Card {
  public:
	EmptyCard();
	~EmptyCard() override = default;

	[[nodiscard]] std::string GetTopText() const override;
	[[nodiscard]] std::string GetBottomText() const override;

	InteractionResult Interact(PlayerCard &player) override;
};
