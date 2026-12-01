#include "game.hpp"
#include "../entity/card/exitCard.hpp"
#include "../graphics/floatingText.hpp"
#include "board.hpp"
#include <algorithm>
#include <memory>
#include <raylib.h>
#include <raymath.h>

// TODO:
// Implement complete GAME OVER and RESTRT AFTER LOSE
// Add damage multiplicator and potions like double damage, poision etc.
//

void Game::Init() {
	textureManager.loadAll();

	board.Init();
	spellPage.Init();

	currentState = GameState::BOARD;

	spellsButton.text = "SPELLS";
	goBackButton.text = "<";
	returnToMenuButton.text = "RETURN TO MENU";

	UpdateButtonPos();

	Reset();
}

void Game::Reset() {
	currentState = GameState::BOARD;
	spellPage.Reset();
	board.Reset();
	actionsToTake = GetRandomValue(13, 25);
	actionsTaken = 0;
	roomsCleared = 0;

	wasActionTaken = false;
}

void Game::Update() {
	board.Update(screenShake);
	board.UpdateHighlights(selectedSpell);
	board.RecalculateDrawindVariables(spellsButton.rect.height);
	screenShake.update(GetFrameTime());

	EffectManager::Get().Update(GetFrameTime());

	gestureInput.Update();

	UpdateButtonPos();

	if (wasActionTaken) {
		actionsTaken++;
		board.OnActionUpdate(screenShake);
		wasActionTaken = false;
	}

	if (spellsButton.IsClicked(GetMousePosition()) &&
		currentState != GameState::LOST) {
		currentState == GameState::SPELLS ? currentState = GameState::BOARD
										  : currentState = GameState::SPELLS;
	}

	if (goBackButton.IsClicked(GetMousePosition()) &&
		currentState != GameState::LOST) {
		currentState = GameState::RETURN_TO_MENU;
	}

	spellsButton.Update(GetMousePosition());
	goBackButton.Update(GetMousePosition());

	switch (currentState) {
	case GameState::BOARD:
		UpdateBoardState();
		break;
	case GameState::SPELLS:
		UpdatePickablesState();
		break;
	case GameState::TARGETTING:
		UpdateTargettingState();
		break;
	case GameState::LOST:
		UpdateLostState();
		break;
	case GameState::RETURN_TO_MENU:
		break;
	}

	if (actionsTaken >= actionsToTake) {
		actionsTaken = 0;
		actionsToTake = 15;

		board.SpawnCard(std::make_shared<ExitCard>());
	}
}

void Game::Render() {
	Camera2D camera = {.offset = {.x = 0, .y = 0},
					   .target = {.x = 0, .y = 0},
					   .rotation = 0.0F,
					   .zoom = 1.0F};

	camera.offset = screenShake.offset;
	BeginMode2D(camera);

	board.Render(textureManager);

	if (currentState == GameState::SPELLS) {
		spellPage.Render(*board.GetPlayer(), textureManager);
	}

	EndMode2D();

	spellsButton.Draw(GetFontDefault());
	goBackButton.Draw(GetFontDefault());

	EffectManager::Get().Draw();

	DrawText(std::to_string(board.GetPlayer()->coins).c_str(),
			 GetScreenWidth() / 2, 40, 45, DARKGREEN);

	if (currentState == GameState::LOST) {
		RenderLose();
	}

	ui.Render(board.GetPlayer(), actionsTaken, actionsToTake);
}

void Game::RenderLose() {
	const float rectangleHeight{150};
	Vector2 recPos{0, (GetScreenHeight() - rectangleHeight) / 2};

	DrawRectangleV(recPos,
				   {static_cast<float>(GetScreenWidth()), rectangleHeight},
				   ColorAlpha(BLACK, 0.5));

	std::string mainText{"GAME LOST"};
	std::string scoreText{
		"SCORE:  " + std::to_string(board.GetPlayer()->coins) +
		"  ROOMS CLEARED:  " + std::to_string(roomsCleared)};

	int fontSize = 60;
	int spacing = 4;

	Vector2 mainTextSize =
		MeasureTextEx(GetFontDefault(), mainText.c_str(), fontSize, spacing);

	Vector2 mainFinalPos{{(GetScreenWidth() - mainTextSize.x) / 2},
						 {(GetScreenHeight() - mainTextSize.y) / 2}};

	DrawTextEx(GetFontDefault(), mainText.c_str(), mainFinalPos, fontSize,
			   spacing, RED);

	int scoreFontSize = 30;

	Vector2 scoreTextSize = MeasureTextEx(GetFontDefault(), scoreText.c_str(),
										  scoreFontSize, spacing);

	Vector2 scoreFinalPos{
		{(GetScreenWidth() - scoreTextSize.x) / 2},
		{static_cast<float>((GetScreenHeight() - scoreTextSize.y) / 2 +
							scoreTextSize.y * 1.5)}};

	DrawTextEx(GetFontDefault(), scoreText.c_str(), scoreFinalPos,
			   scoreFontSize, spacing, BLUE);

	returnToMenuButton.Draw(GetFontDefault());
}

void Game::UpdateButtonPos() {
	int btnWidth = gfx::cellWidth;
	int btnHeight = 50 * gfx::userFontScale;

	spellsButton.rect = {
		.x = static_cast<float>(GetScreenWidth() / 2 - btnWidth / 2),
		.y = static_cast<float>(GetScreenHeight() - 40 - btnHeight),
		.width = static_cast<float>(btnWidth),
		.height = static_cast<float>(btnHeight)};

	goBackButton.rect = {
		.x = static_cast<float>(GetScreenWidth() / 2 - btnWidth - btnWidth / 2 -
								board.GetSpacing()),
		.y = static_cast<float>(GetScreenHeight() - 40 - btnHeight),
		.width = static_cast<float>(btnWidth),
		.height = static_cast<float>(btnHeight)};

	returnToMenuButton.rect = {
		.x = static_cast<float>(GetScreenWidth() / 2 - btnWidth / 2),
		.y = static_cast<float>(GetScreenHeight() / 2 + btnHeight * 2.0),
		.width = static_cast<float>(btnWidth),
		.height = static_cast<float>(btnHeight)};
}

void Game::UpdateBoardState() {
	if (CheckCollisionPointRec(gestureInput.GetTouchPointStart(),
							   board.GetTouchRec()) &&
		(gestureInput.GetGestureRecorded() != GESTURE_NONE)) {
		if (gestureInput.GetGestureRecorded() !=
			gestureInput.GetLastGestureRecorded()) {

			Vector2 direction{};

			switch (gestureInput.GetGestureRecorded()) {
			case GESTURE_SWIPE_DOWN:
				direction = {.x = 0, .y = 1};
				break;
			case GESTURE_SWIPE_UP:
				direction = {.x = 0, .y = -1};
				break;
			case GESTURE_SWIPE_LEFT:
				direction = {.x = -1, .y = 0};
				break;
			case GESTURE_SWIPE_RIGHT:
				direction = {.x = 1, .y = 0};
				break;
			default:
				break;
			}

			BoardActionResult actionResult = board.HandleSwipe(direction);
			wasActionTaken = actionResult.turnConsumed;

			if (actionResult.event == GameEvent::ADVANCE_ROOM) {
				board.AdvanceRoom();
				roomsCleared++;
			}

			screenShake.trigger();

			board.RemoveDeadEntities();
		}
	}

	if (board.GetPlayer()->hp <= 0) {
		currentState = GameState::LOST;
	}
}

void Game::UpdatePickablesState() {

	selectedSpell = spellPage.UpdateAndGetSelected(*board.GetPlayer());

	if (selectedSpell != nullptr) {
		currentState = GameState::TARGETTING;
	}
}

void Game::UpdateTargettingState() {
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		std::shared_ptr<Card> target =
			board.GetCellAtPosition(GetMousePosition());

		if (target == nullptr) {
			currentState = GameState::BOARD;
			selectedSpell = nullptr;
		}

		if (target != nullptr && selectedSpell != nullptr) {
			if (selectedSpell->Interact(target)) {
				auto &spells = board.GetPlayer()->pickables;

				auto it =
					std::find(spells.begin(), spells.end(), selectedSpell);

				if (it != spells.end()) {
					spells.erase(it);
					wasActionTaken = true;
				}
			}

			currentState = GameState::BOARD;
			selectedSpell = nullptr;
		}
	}
}

void Game::UpdateLostState() {
	if (returnToMenuButton.IsClicked(GetMousePosition())) {
		currentState = GameState::RETURN_TO_MENU;
	}
	returnToMenuButton.Update(GetMousePosition());
}
