#pragma once

#include "card.hpp"

class MeleWeaponCard : public Card {
  public:
	MeleWeaponCard();
	~MeleWeaponCard() override = default;

	[[nodiscard]] std::string GetTopText() const override;
	[[nodiscard]] std::string GetBottomText() const override;

	InteractionResult Interact(PlayerCard &player) override;

	int minAttack;
	int maxAttack;

	int currentDurability;
	int maxDurability;
};
