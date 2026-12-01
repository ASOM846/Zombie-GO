#include "bombCard.hpp"
#include "card.hpp"
#include "emptyCard.hpp"
#include <raylib.h>
#include <string>

BombCard::BombCard() {
	damage = GetRandomValue(8, 8);
	name = "BOMB";

	textureId = TextureId::BOMB_0;

	turnsToExplosion = GetRandomValue(2, 5);
	counter = 0;
}

std::string BombCard::GetTopText() const {
	return {name};
}

std::string BombCard::GetBottomText() const {
	return std::to_string(damage);
}

[[nodiscard]] int BombCard::GetMaxCounterLength() const {
	return turnsToExplosion;
}

[[nodiscard]] int BombCard::GetCurrentCounterLenght() const {
	return counter;
}

InteractionResult BombCard::Interact(PlayerCard &player) {
	return {.replace = false, .replaceInto = nullptr, .event = GameEvent::NONE};
}

InteractionResult BombCard::AutoAction(PlayerCard &player) {
	if (turnsToExplosion <= counter) {
		return {.replace = true,
				.replaceInto = std::make_shared<EmptyCard>(),
				.event = GameEvent::BOMB_EXPLOSION};
	}

	counter++;
	return {.replace = false, .replaceInto = nullptr, .event = GameEvent::NONE};
}
