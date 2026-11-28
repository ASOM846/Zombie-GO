#include "emptyCard.hpp"
#include "card.hpp"
#include "playerCard.hpp"

EmptyCard::EmptyCard() {
	name = "EMPTY";
	textureId = TextureId::NONE;
}

void EmptyCard::RenderContent(Vector2 position, Vector2 cellSize,
							  TextureManager &tm) {}

std::string EmptyCard::GetTopText() const {
	return name;
}

std::string EmptyCard::GetBottomText() const {
	return {};
}

InteractionResult EmptyCard::Interact(PlayerCard &player) {
	return {.replace = true, .replaceInto = nullptr};
}
