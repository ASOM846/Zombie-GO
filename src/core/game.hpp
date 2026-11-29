#pragma once

#include <raylib.h>

#include "../graphics/screenShake.hpp"
#include "../textureManager.hpp"
#include "board.hpp"
#include "button.hpp"
#include "gestureInput.hpp"
#include "spellPage.hpp"
#include "ui.hpp"

enum class GameState {
	BOARD,
	SPELLS,
	TARGETTING,

	LOST,

	RETURN_TO_MENU,
};

class Game {
  public:
	void Init();
	void Reset();

	void Update();
	void Render();

	Board &GetBoard() { return board; };

	TextureManager *GetTextureManager() { return &textureManager; }

	GameState &GetCurrentState() { return currentState; }

  private:
	void RenderLose();
	void UpdateButtonPos();

	void UpdateBoardState();
	void UpdatePickablesState();
	void UpdateTargettingState();
	void UpdateLostState();

	GameState currentState;

	Board board;

	GestureInput gestureInput;

	SpellPage spellPage;

	Button spellsButton;
	Button goBackButton;
	Button returnToMenuButton;

	std::shared_ptr<Pickable> selectedSpell{nullptr};

	bool wasActionTaken;

	Ui ui;
	TextureManager textureManager;
	ScreenShake screenShake;

	int actionsToTake;
	int actionsTaken;

	int roomsCleared;
};
