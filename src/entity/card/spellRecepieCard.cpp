#include "spellRecepieCard.hpp"
#include "../spell/spell.hpp"
#include "card.hpp"
#include "playerCard.hpp"

#include <functional>
#include <vector>

SpellRecepieCard::SpellRecepieCard() {
	name = "PICKABLE";

	auto GetRandomSpell = []() {
		std::vector<std::pair<int, std::function<std::shared_ptr<Pickable>()>>>
			weightedPool = {
				{10, []() { return std::make_shared<MedkitPickable>(); }},
				{10, []() { return std::make_shared<MolotowPickable>(); }}};

		int totalWeight = 0;
		for (const auto &entry : weightedPool) {
			totalWeight += entry.first;
		}

		int roll = GetRandomValue(0, totalWeight - 1);

		int currentSum = 0;
		for (const auto &entry : weightedPool) {
			currentSum += entry.first;
			if (roll < currentSum) {
				return entry.second();
			}
		}
	};

	pickable = GetRandomSpell();

	textureId = pickable->textureId;
}

std::string SpellRecepieCard::GetTopText() const {
	return name;
}

std::string SpellRecepieCard::GetBottomText() const {
	return pickable->name;
}

InteractionResult SpellRecepieCard::Interact(PlayerCard &player) {
	player.pickables.push_back(pickable);

	return {.replace = true, .replaceInto = nullptr};
}
