/*
 * This file is part of EasyRPG Player.
 *
 * EasyRPG Player is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * EasyRPG Player is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with EasyRPG Player. If not, see <http://www.gnu.org/licenses/>.
 */

// Headers
#include "input_buttons.h"
#include "keys.h"
#include "game_config.h"

Input::ButtonMappingArray Input::GetDefaultButtonMappings() {
	return {
#if defined(USE_JOYSTICK) && defined(SUPPORT_JOYSTICK)
		{UP, Keys::JOY_DPAD_UP},
		{DOWN, Keys::JOY_DPAD_DOWN},
		{LEFT, Keys::JOY_DPAD_LEFT},
		{RIGHT, Keys::JOY_DPAD_RIGHT},
		{DECISION, Keys::JOY_A},
		{CANCEL, Keys::JOY_B},
		{CANCEL, Keys::JOY_X},
		{SHIFT, Keys::JOY_Y},
		{N0, Keys::JOY_LSTICK},
		{N5, Keys::JOY_RSTICK},
		{DEBUG_THROUGH, Keys::JOY_SHOULDER_LEFT},
		{TOGGLE_FPS, Keys::JOY_SHOULDER_RIGHT},
		{SETTINGS_MENU, Keys::JOY_START},
		{RESET, Keys::JOY_BACK},
		{FAST_FORWARD_A, Keys::JOY_RTRIGGER_FULL},
		{DEBUG_MENU, Keys::JOY_LTRIGGER_FULL},
#endif
		// Touchscreen
		{N0, Keys::N0},
		{N1, Keys::N1},
		{N2, Keys::N2},
		{N3, Keys::N3},
		{N4, Keys::N4},
		{N5, Keys::N5},
		{N6, Keys::N6},
		{N7, Keys::N7},
		{N8, Keys::N8},
		{N9, Keys::N9},
		{PLUS, Keys::KP_ADD},
		{MINUS, Keys::KP_SUBTRACT},
		{MULTIPLY, Keys::KP_MULTIPLY},
		{DIVIDE, Keys::KP_DIVIDE},
		{PERIOD, Keys::KP_PERIOD},
		{CANCEL, Keys::JOY_TOUCH},

#if defined(USE_JOYSTICK_AXIS) && defined(SUPPORT_JOYSTICK_AXIS)
		{UP, Keys::JOY_LSTICK_UP},
		{DOWN, Keys::JOY_LSTICK_DOWN},
		{LEFT, Keys::JOY_LSTICK_LEFT},
		{RIGHT, Keys::JOY_LSTICK_RIGHT},
		{N1, Keys::JOY_RSTICK_DOWN_LEFT},
		{N2, Keys::JOY_RSTICK_DOWN},
		{N3, Keys::JOY_RSTICK_DOWN_RIGHT},
		{N4, Keys::JOY_RSTICK_LEFT},
		{N6, Keys::JOY_RSTICK_RIGHT},
		{N7, Keys::JOY_RSTICK_UP_LEFT},
		{N8, Keys::JOY_RSTICK_UP},
		{N9, Keys::JOY_RSTICK_UP_RIGHT}
#endif
	};
}

Input::KeyNamesArray Input::GetInputKeyNames() {
	return {
		{Keys::JOY_DPAD_UP, "방향키 위"},
		{Keys::JOY_DPAD_DOWN, "방향키 아래"},
		{Keys::JOY_DPAD_LEFT, "방향키 왼쪽"},
		{Keys::JOY_DPAD_RIGHT, "방향키 오른쪽"},
		{Keys::JOY_A, "A"},
		{Keys::JOY_B, "B"},
		{Keys::JOY_X, "X"},
		{Keys::JOY_Y, "Y"},
		{Keys::JOY_SHOULDER_LEFT, "L"},
		{Keys::JOY_SHOULDER_RIGHT, "R"},
		{Keys::JOY_LTRIGGER_FULL, "ZL"},
		{Keys::JOY_RTRIGGER_FULL, "ZR"},
		{Keys::JOY_BACK, "- 버튼"},
		{Keys::JOY_START, "+ 버튼"},
		{Keys::JOY_LSTICK, "L 스틱 누르기"},
		{Keys::JOY_RSTICK, "R 스틱 누르기"},
		{Keys::JOY_LSTICK_UP, "L 스틱 위"},
		{Keys::JOY_LSTICK_DOWN, "L 스틱 아래"},
		{Keys::JOY_LSTICK_LEFT, "L 스틱 왼쪽"},
		{Keys::JOY_LSTICK_RIGHT, "L 스틱 오른쪽"},
		{Keys::JOY_RSTICK_UP, "R 스틱 위"},
		{Keys::JOY_RSTICK_DOWN, "R 스틱 아래"},
		{Keys::JOY_RSTICK_LEFT, "R 스틱 왼쪽"},
		{Keys::JOY_RSTICK_RIGHT, "R 스틱 오른쪽"},
		{Keys::JOY_RSTICK_UP_LEFT, "R 스틱 왼쪽 위"},
		{Keys::JOY_RSTICK_UP_RIGHT, "R 스틱 오른쪽 위"},
		{Keys::JOY_RSTICK_DOWN_LEFT, "R 스틱 왼쪽 아래"},
		{Keys::JOY_RSTICK_DOWN_RIGHT, "R 스틱 오른쪽 아래"},
		// Touchscreen
		{Keys::N0, "터치 0"},
		{Keys::N1, "터치 1"},
		{Keys::N2, "터치 2"},
		{Keys::N3, "터치 3"},
		{Keys::N4, "터치 4"},
		{Keys::N5, "터치 5"},
		{Keys::N6, "터치 6"},
		{Keys::N7, "터치 7"},
		{Keys::N8, "터치 8"},
		{Keys::N9, "터치 9"},
		{Keys::KP_ADD, "터치 +"},
		{Keys::KP_SUBTRACT, "터치 -"},
		{Keys::KP_MULTIPLY, "터치 *"},
		{Keys::KP_DIVIDE, "터치 /"},
		{Keys::KP_PERIOD, "터치 ."},
		{Keys::JOY_TOUCH, "터치 로고"}
	};
}

void Input::GetSupportedConfig(Game_ConfigInput& cfg) {
	cfg.gamepad_swap_ab_and_xy.SetOptionVisible(true);
	cfg.gamepad_swap_analog.SetOptionVisible(true);
	cfg.gamepad_swap_dpad_with_buttons.SetOptionVisible(true);
}
