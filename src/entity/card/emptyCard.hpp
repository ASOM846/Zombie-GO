#pragma once

#include "card.hpp"

class EmptyCard : public Card {
  public:
	EmptyCard();
	~EmptyCard() override = default;

	void RenderContent(Vector2 position, Vector2 cellSize,
					   TextureManager &tm) override;

	[[nodiscard]] std::string GetTopText() const override;
	[[nodiscard]] std::string GetBottomText() const override;

	InteractionResult Interact(PlayerCard &player) override;
};
