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

#ifndef EP_INPUT_BUTTONS_H
#define EP_INPUT_BUTTONS_H

// Headers
#include <vector>
#include <array>
#include <cassert>
#include <cstdint>
#include <initializer_list>
#include <algorithm>
#include <ostream>

#include <lcf/enum_tags.h>
#include "flat_map.h"
#include "keys.h"

struct Game_ConfigInput;

#if USE_SDL==1
#include "platform/sdl/axis.h"
#endif

/**
 * Input namespace.
 */
namespace Input {
	/** Input buttons list. */
	enum InputButton : uint8_t {
		UP,
		DOWN,
		LEFT,
		RIGHT,
		DECISION,
		CANCEL,
		SHIFT,
		N0,
		N1,
		N2,
		N3,
		N4,
		N5,
		N6,
		N7,
		N8,
		N9,
		PLUS,
		MINUS,
		MULTIPLY,
		DIVIDE,
		PERIOD,
		DEBUG_MENU,
		DEBUG_THROUGH,
		DEBUG_SAVE,
		DEBUG_ABORT_EVENT,
		DEBUG_MESSAGE_FAST_FORWARD,
		SETTINGS_MENU,
		TOGGLE_FPS,
		TAKE_SCREENSHOT,
		SHOW_LOG,
		RESET,
		PAGE_UP,
		PAGE_DOWN,
		MOUSE_LEFT,
		MOUSE_RIGHT,
		MOUSE_MIDDLE,
		SCROLL_UP,
		SCROLL_DOWN,
		FAST_FORWARD_A,
		FAST_FORWARD_B,
		TOGGLE_FULLSCREEN,
		TOGGLE_ZOOM,
		BUTTON_COUNT
	};

	constexpr auto kInputButtonNames = lcf::makeEnumTags<InputButton>(
		"UP",
		"DOWN",
		"LEFT",
		"RIGHT",
		"DECISION",
		"CANCEL",
		"SHIFT",
		"N0",
		"N1",
		"N2",
		"N3",
		"N4",
		"N5",
		"N6",
		"N7",
		"N8",
		"N9",
		"PLUS",
		"MINUS",
		"MULTIPLY",
		"DIVIDE",
		"PERIOD",
		"DEBUG_MENU",
		"DEBUG_THROUGH",
		"DEBUG_SAVE",
		"DEBUG_ABORT_EVENT",
		"DEBUG_MESSAGE_FAST_FORWARD",
		"SETTINGS_MENU",
		"TOGGLE_FPS",
		"TAKE_SCREENSHOT",
		"SHOW_LOG",
		"RESET",
		"PAGE_UP",
		"PAGE_DOWN",
		"MOUSE_LEFT",
		"MOUSE_RIGHT",
		"MOUSE_MIDDLE",
		"SCROLL_UP",
		"SCROLL_DOWN",
		"FAST_FORWARD_A",
		"FAST_FORWARD_B",
		"TOGGLE_FULLSCREEN",
		"TOGGLE_ZOOM");
	static_assert(kInputButtonNames.size() == static_cast<size_t>(BUTTON_COUNT));

	constexpr auto kInputButtonHelp = lcf::makeEnumTags<InputButton>(
		"위쪽 방향",
		"아래쪽 방향",
		"왼쪽 방향",
		"오른쪽 방향",
		"결정 (Enter) 키",
		"취소 (ESC) 키",
		"Shift 키",
		"숫자 0",
		"숫자 1",
		"숫자 2",
		"숫자 3",
		"숫자 4",
		"숫자 5",
		"숫자 6",
		"숫자 7",
		"숫자 8",
		"숫자 9",
		"더하기 키",
		"빼기 키",
		"곱하기 키",
		"나누기 키",
		"마침표 키",
		"(테스트 플레이) 디버그 메뉴를 엽니다",
		"(테스트 플레이) 벽을 통과해 걷습니다",
		"(테스트 플레이) 저장 메뉴를 엽니다",
		"(테스트 플레이) 실행 중인 이벤트를 중단합니다",
		"(테스트 플레이) 메시지를 빠르게 넘깁니다",
		"이 설정 메뉴를 엽니다",
		"FPS 표시를 켜거나 끕니다",
		"스크린샷을 찍습니다",
		"화면에 콘솔 로그를 표시합니다",
		"타이틀 화면으로 리셋합니다",
		"메뉴에서 한 페이지 위로 이동합니다",
		"메뉴에서 한 페이지 아래로 이동합니다",
		"마우스 왼쪽 버튼",
		"마우스 오른쪽 버튼",
		"마우스 가운데 버튼",
		"스크롤 위로",
		"스크롤 아래로",
		"게임을 {}배속으로 실행합니다",
		"게임을 {}배속으로 실행합니다",
		"전체 화면 모드를 전환합니다",
		"창 확대 배율을 전환합니다");
	static_assert(kInputButtonHelp.size() == static_cast<size_t>(BUTTON_COUNT));

	/**
	 * Names of the buttons shown in the settings scene.
	 * kInputButtonNames is not used for this purpose because these names are
	 * identifiers in the configuration file and in input logs.
	 */
	constexpr auto kInputButtonDisplayNames = lcf::makeEnumTags<InputButton>(
		"위",
		"아래",
		"왼쪽",
		"오른쪽",
		"결정",
		"취소",
		"Shift",
		"숫자 0",
		"숫자 1",
		"숫자 2",
		"숫자 3",
		"숫자 4",
		"숫자 5",
		"숫자 6",
		"숫자 7",
		"숫자 8",
		"숫자 9",
		"더하기",
		"빼기",
		"곱하기",
		"나누기",
		"마침표",
		"디버그 메뉴",
		"벽 통과",
		"디버그 저장",
		"이벤트 중단",
		"메시지 빨리 넘기기",
		"설정 메뉴",
		"FPS 표시",
		"스크린샷 찍기",
		"로그 표시",
		"리셋",
		"페이지 위로",
		"페이지 아래로",
		"마우스 왼쪽",
		"마우스 오른쪽",
		"마우스 가운데",
		"스크롤 위로",
		"스크롤 아래로",
		"빨리 감기 A",
		"빨리 감기 B",
		"전체 화면 전환",
		"창 확대 전환");
	static_assert(kInputButtonDisplayNames.size() == static_cast<size_t>(BUTTON_COUNT));

	/**
	 * Return true if the given button is a system button.
	 * System buttons are refreshed on every physical frame
	 * and do not affect the game logic.
	 */
	constexpr bool IsSystemButton(InputButton b) {
		switch (b) {
			case TOGGLE_FPS:
			case TAKE_SCREENSHOT:
			case SHOW_LOG:
			case TOGGLE_ZOOM:
			case FAST_FORWARD_A:
			case FAST_FORWARD_B:
				return true;
			default:
				return false;
		}
	}

	/**
	 * Protected buttons are buttons where unmapping them makes the Player unusable.
	 * @return true when the button is protected
	 */
	constexpr bool IsProtectedButton(InputButton b) {
		switch (b) {
			case UP:
			case DOWN:
			case LEFT:
			case RIGHT:
			case DECISION:
			case CANCEL:
			case SETTINGS_MENU: // Not really critical but needs a way to enter it
				return true;
			default:
				return false;
		}
	}

	namespace Direction {
		enum InputDirection : uint8_t {
			NONE = 0,
			DOWNLEFT = 1,
			DOWN = 2,
			DOWNRIGHT = 3,
			LEFT = 4,
			CENTER = 5,
			RIGHT = 6,
			UPLEFT = 7,
			UP = 8,
			UPRIGHT = 9,
			NUM_DIRECTIONS = 10,
		};

		static constexpr auto kInputDirectionNames = lcf::makeEnumTags<InputDirection>(
			"NONE",
			"DOWNLEFT",
			"DOWN",
			"DOWNRIGHT",
			"LEFT",
			"CENTER",
			"RIGHT",
			"UPLEFT",
			"UP",
			"UPRIGHT");
		static_assert(kInputDirectionNames.size() == static_cast<size_t>(NUM_DIRECTIONS));
	};

	using ButtonMappingArray = FlatUniqueMultiMap<InputButton,Keys::InputKey>;

	/** A mapping for a button to a input key */
	using ButtonMapping = ButtonMappingArray::pair_type;

	inline std::ostream& operator<<(std::ostream& os, ButtonMapping bm) {
		os << "{ " << kInputButtonNames.tag(bm.first) << ", " << Keys::kInputKeyNames.tag(bm.second) << " }";
		return os;
	}

	using DirectionMappingArray = FlatUniqueMultiMap<Direction::InputDirection, InputButton>;

	/** A mapping for a single direction to a button */
	using DirectionMapping = DirectionMappingArray::pair_type;

	inline std::ostream& operator<<(std::ostream& os, DirectionMapping dm) {
		os << "{ " << Direction::kInputDirectionNames.tag(dm.first) << ", " << kInputButtonNames.tag(dm.second) << " }";
		return os;
	}

	/** Provides platform-specific, human readable name for an input key */
	using KeyNamesArray = std::vector<std::pair<Keys::InputKey, std::string>>;

	/** Returns default button mappings */
	ButtonMappingArray GetDefaultButtonMappings();

	/** Returns platform-specific, human readable name for an input key */
	KeyNamesArray GetInputKeyNames();

	/** Used to declare which config options are available */
	void GetSupportedConfig(Game_ConfigInput& cfg);

#if USE_SDL==1
	SdlAxis GetSdlAxis();
#endif
}

#endif
