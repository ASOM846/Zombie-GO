#pragma once

#include "card.hpp"

class CoinCard : public Card {
  public:
	CoinCard();
	CoinCard(int value);
	~CoinCard() override = default;

	[[nodiscard]] std::string GetTopText() const override;
	[[nodiscard]] std::string GetBottomText() const override;

	InteractionResult Interact(PlayerCard &player) override;

	int value;
};
