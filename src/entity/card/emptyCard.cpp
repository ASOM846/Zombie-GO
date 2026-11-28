#include "emptyCard.hpp"
#include "card.hpp"
#include "playerCard.hpp"

EmptyCard::EmptyCard() {
	name = "EMPTY";
	textureId = TextureId::NONE;
}

std::string EmptyCard::GetTopText() const {
	return name;
}

std::string EmptyCard::GetBottomText() const {
	return {};
}

InteractionResult EmptyCard::Interact(PlayerCard &player) {
	return {.replace = true, .replaceInto = nullptr};
}
