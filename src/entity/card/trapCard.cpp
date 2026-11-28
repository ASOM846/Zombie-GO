#include "trapCard.hpp"
#include "playerCard.hpp"

TrapCard::TrapCard() {
	name = "TRAP";
	attack = GetRandomValue(1, 8);
	textureId = TextureId::TRAP_0;
}

std::string TrapCard::GetTopText() const {
	return name;
}

std::string TrapCard::GetBottomText() const {
	return std::to_string(attack);
}

InteractionResult TrapCard::Interact(PlayerCard &player) {
	player.TakeDamage(attack);

	return {.replace = true, .replaceInto = nullptr};
}
