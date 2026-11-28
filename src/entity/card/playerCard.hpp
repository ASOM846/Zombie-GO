#pragma once

#include "card.hpp"
#include "weaponCard.hpp"
#include <memory>
#include <vector>

class Pickable;

class PlayerCard : public Card {
  public:
	PlayerCard();
	~PlayerCard() override = default;

	[[nodiscard]] std::string GetTopText() const override;
	[[nodiscard]] std::string GetBottomText() const override;

	[[nodiscard]] int GetMaxCounterLength() const override;
	[[nodiscard]] int GetCurrentCounterLenght() const override;

	InteractionResult Interact(PlayerCard &player) override;

	void CollectCoin(int value);

	void Heal(int amount);

	std::shared_ptr<MeleWeaponCard> currentWeapon;

	std::vector<std::shared_ptr<Pickable>> pickables;

	int maxHp;

	int coins;
};
