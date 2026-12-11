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

#ifndef EP_GAME_CONFIG_H
#define EP_GAME_CONFIG_H

/**
 * This class manages global engine configuration.
 * For game specific settings see Game_ConfigGame.
 *
 * @see Game_ConfigGame
 */

#include "config_param.h"
#include "filesystem.h"
#include "options.h"
#include "input_buttons.h"
#include "utils.h"

class CmdlineParser;

namespace ConfigEnum {
	enum class ScalingMode {
		/** Nearest neighbour to fit screen */
		Nearest,
		/** Like NN but only scales to integers */
		Integer,
		/** Integer followed by Bilinear downscale to fit screen */
		Bilinear,
	};

	enum class GameResolution {
		/** 320x240 */
		Original,
		/** 416x240 */
		Widescreen,
		/** 560x240 */
		Ultrawide
	};

	enum class StartupLogos {
		None,
		Custom,
		All
	};

	enum class StartupLangSelect {
		Never,
		/* Shows language screen when no saves are found */
		FirstStartup,
		/* Always show the language screen before the title */
		Always
	};

	enum class ShowFps {
		/** Do not show */
		OFF,
		/** When windowed: Title bar, fullscreen: Overlay */
		ON,
		/** Always overlay */
		Overlay
	};
};

#ifdef HAVE_FLUIDLITE
#define EP_FLUID_NAME "FluidLite"
#else
#define EP_FLUID_NAME "FluidSynth"
#endif

struct Game_ConfigPlayer {
	StringConfigParam autobattle_algo{ "", "", "", "", "" };
	StringConfigParam enemyai_algo{ "", "", "", "", "" };
	BoolConfigParam settings_autosave{ "종료 시 설정 저장", "종료할 때 설정을 자동으로 저장합니다", "Player", "SettingsAutosave", false };
	BoolConfigParam settings_in_title{ "타이틀에 설정 표시", "타이틀 화면에 설정 메뉴 항목을 표시합니다", "Player", "SettingsInTitle", false };
	BoolConfigParam settings_in_menu{ "메뉴에 설정 표시", "메뉴 화면에 설정 메뉴 항목을 표시합니다", "Player", "SettingsInMenu", false };
	EnumConfigParam<ConfigEnum::StartupLogos, 3> show_startup_logos{
		"시작 로고", "시작할 때 표시할 로고", "Player", "StartupLogos", ConfigEnum::StartupLogos::Custom,
		Utils::MakeSvArray("없음", "게임 로고만", "모두"),
		Utils::MakeSvArray("none", "custom", "all"),
		Utils::MakeSvArray("추가 로고를 표시하지 않습니다", "게임에 포함된 전용 로고만 표시합니다", "RPG 만들기 원본 로고를 포함해 모든 로고를 표시합니다")};
	PathConfigParam font1 { "글꼴 1", "글꼴 1과 2 중 어느 것을 쓸지는 게임이 정합니다", "Player", "Font1", "" };
	RangeConfigParam<int> font1_size { "글꼴 1 크기", "", "Player", "Font1Size", 12, 6, 16};
	PathConfigParam font2 { "글꼴 2", "글꼴 1과 2 중 어느 것을 쓸지는 게임이 정합니다", "Player", "Font2", "" };
	RangeConfigParam<int> font2_size { "글꼴 2 크기", "", "Player", "Font2Size", 12, 6, 16};
	EnumConfigParam<ConfigEnum::StartupLangSelect, 3> lang_select_on_start {
		"시작 시 언어 메뉴", "게임을 시작하기 전에 언어 메뉴를 표시합니다", "Player", "StartupLangSelect", ConfigEnum::StartupLangSelect::FirstStartup,
		Utils::MakeSvArray("안 함", "첫 실행 시", "항상"),
		Utils::MakeSvArray("never", "FirstStartup", "always"),
		Utils::MakeSvArray("시작할 때 언어 메뉴를 표시하지 않습니다", "첫 실행 시(세이브 파일이 없을 때) 표시합니다", "타이틀 화면 전에 항상 언어 메뉴를 표시합니다") };
	BoolConfigParam lang_select_in_title{ "타이틀에 언어 메뉴 표시", "타이틀 화면에 언어 메뉴 항목을 표시합니다", "Player", "LanguageInTitle", true };
	BoolConfigParam log_enabled{ "로그 기록", "진단 메시지를 로그 파일에 기록합니다", "Player", "Logging", true };
	RangeConfigParam<int> screenshot_scale { "스크린샷 확대 배율", "스크린샷을 지정한 배율로 확대합니다", "Player", "ScreenshotScale", 1, 1, 24};
	BoolConfigParam screenshot_timestamp{ "스크린샷 타임스탬프", "파일 이름에 현재 날짜와 시간을 붙입니다", "Player", "ScreenshotTimestamp", true };
	BoolConfigParam automatic_screenshots{ "자동 스크린샷", "주기적으로 스크린샷을 찍습니다", "Player", "AutomaticScreenshots", false };
	RangeConfigParam<int> automatic_screenshots_interval{ "스크린샷 간격", "자동 스크린샷을 찍는 간격 (초)", "Player", "AutomaticScreenshotsInterval", 30, 1, 999999 };
	BoolConfigParam prefer_easyrpg_map_files{ "EasyRPG 맵 파일 우선", "EasyRPG 맵 파일(.emu)을 먼저 불러오고, 없으면 RPG 만들기 맵 파일(.lmu)을 사용합니다", "Player", "PreferEasyRpgMapFiles", true };

	void Hide();
};

struct Game_ConfigVideo {
	LockedConfigParam<std::string> renderer{ "렌더러", "렌더링 엔진", "auto" };
	BoolConfigParam vsync{ "수직 동기화", "수직 동기화(V-Sync)를 켜거나 끕니다 (권장: 켬)", "Video", "Vsync", true };
	BoolConfigParam fullscreen{ "전체 화면", "전체 화면과 창 모드를 전환합니다", "Video", "Fullscreen", true };
	EnumConfigParam<ConfigEnum::ShowFps, 3> fps{
		"FPS 표시", "FPS 카운터 표시 방식", "Video", "Fps", ConfigEnum::ShowFps::OFF,
		Utils::MakeSvArray("[끔]", "[켬]", "오버레이"),
		Utils::MakeSvArray("off", "on", "overlay"),
		Utils::MakeSvArray("FPS 카운터를 표시하지 않습니다", "FPS 카운터를 표시합니다", "FPS 카운터를 항상 화면 안에 표시합니다")};
	RangeConfigParam<int> fps_limit{ "프레임 제한", "초당 프레임 수 제한을 설정합니다 (권장: 60)", "Video", "FpsLimit", DEFAULT_FPS, 0, 99999 };
	ConfigParam<int> window_zoom{ "창 확대", "창 확대 배율을 전환합니다", "Video", "WindowZoom", 2 };
	EnumConfigParam<ConfigEnum::ScalingMode, 3> scaling_mode{ "스케일링 방식", "화면 출력을 확대하는 방식", "Video", "ScalingMode", ConfigEnum::ScalingMode::Nearest,
		Utils::MakeSvArray("최근접", "정수 배율", "쌍선형"),
		Utils::MakeSvArray("nearest", "integer", "bilinear"),
		Utils::MakeSvArray("화면 크기에 맞춰 확대합니다 (픽셀이 고르지 않을 수 있음)", "게임 해상도의 정수 배로 확대합니다", "최근접과 같지만 화면을 부드럽게 처리해 픽셀 깨짐을 줄입니다")};
	BoolConfigParam stretch{ "화면 늘리기", "창/화면 너비에 맞춰 늘립니다", "Video", "Stretch", false };
	BoolConfigParam pause_when_focus_lost{ "포커스 잃으면 일시 정지", "프로그램이 백그라운드에 있을 때 일시 정지합니다", "Video", "PauseWhenFocusLost", true };
	BoolConfigParam touch_ui{ "터치 UI", "터치 UI를 표시합니다", "Video", "TouchUi", true };
	EnumConfigParam<ConfigEnum::GameResolution, 3> game_resolution{ "해상도", "게임 해상도입니다. 변경 후 재시작해야 적용됩니다.", "Video", "GameResolution", ConfigEnum::GameResolution::Original,
		Utils::MakeSvArray("기본 (권장)", "와이드스크린 (실험적)", "울트라와이드 (실험적)"),
		Utils::MakeSvArray("original", "widescreen", "ultrawide"),
		Utils::MakeSvArray("기본 해상도 (320x240, 4:3)", "화면 오류가 생길 수 있습니다 (416x240, 16:9)", "화면 오류가 생길 수 있습니다 (560x240, 21:9)")};
	RangeConfigParam<int> screen_scale{ "화면 크기 조정", "화면 크기를 조정합니다 (오버스캔/언더스캔)", "Video", "ScreenScale", 100, 50, 150 };

	// These are never shown and are used to restore the window to the previous position
	ConfigParam<int> window_x{ "", "", "Video", "WindowX", -1 };
	ConfigParam<int> window_y{ "", "", "Video", "WindowY", -1 };
	ConfigParam<int> window_width{ "", "", "Video", "WindowWidth", -1 };
	ConfigParam<int> window_height{ "", "", "Video", "WindowHeight", -1 };

	void Hide();
};

struct Game_ConfigAudio {
	RangeConfigParam<int> music_volume{ "BGM 음량", "배경 음악의 음량", "Audio", "MusicVolume", 100, 0, 100 };
	RangeConfigParam<int> sound_volume{ "효과음 음량", "효과음의 음량", "Audio", "SoundVolume", 100, 0, 100 };
	BoolConfigParam fluidsynth_midi { EP_FLUID_NAME " (SF2)", "SF2 사운드폰트로 MIDI를 재생합니다", "Audio", "Fluidsynth", true };
	BoolConfigParam wildmidi_midi { "WildMidi (GUS)", "GUS 패치로 MIDI를 재생합니다", "Audio", "WildMidi", true };
	BoolConfigParam native_midi { "네이티브 MIDI", "운영체제를 통해 MIDI를 재생합니다", "Audio", "NativeMidi", true };
	LockedConfigParam<std::string> fmmidi_midi { "FmMidi", "내장 MIDI 신시사이저로 MIDI를 재생합니다", "[항상 켬]" };
	PathConfigParam soundfont { "사운드폰트", EP_FLUID_NAME "에서 사용할 사운드폰트", "Audio", "Soundfont", "" };

	void Hide();
};

struct Game_ConfigInput {
	RangeConfigParam<int> speed_modifier_a{ "빨리 감기 A: 속도", "빨리 감기 A의 속도를 설정합니다", "Input", "SpeedModifierA", 3, 2, 100 };
	RangeConfigParam<int> speed_modifier_b{ "빨리 감기 B: 속도", "빨리 감기 B의 속도를 설정합니다", "Input", "SpeedModifierB", 10, 2, 100 };
	BoolConfigParam gamepad_swap_analog{ "패드: 아날로그 스틱 교체", "왼쪽 스틱과 오른쪽 스틱을 서로 바꿉니다", "Input", "GamepadSwapAnalog", false };
	BoolConfigParam gamepad_swap_dpad_with_buttons{ "패드: 방향키/버튼 교체", "방향키와 ABXY 버튼을 서로 바꿉니다", "Input", "GamepadSwapDpad", false };
	BoolConfigParam gamepad_swap_ab_and_xy{ "패드: AB/XY 교체", "A, B 버튼을 X, Y 버튼과 서로 바꿉니다", "Input", "GamepadSwapAbxy", false };
	Input::ButtonMappingArray buttons;

	void Hide();
};

struct Game_Config {
	/** Gameplay subsystem options */
	Game_ConfigPlayer player;

	/** Video subsystem options */
	Game_ConfigVideo video;

	/** Audio subsystem options */
	Game_ConfigAudio audio;

	/** Input subsystem options */
	Game_ConfigInput input;

	/**
	 * Create an application config. This first determines the config file path if any,
	 * loads the config file, then loads command line arguments.
	 */
	static Game_Config Create(CmdlineParser& cp);

	/** @return config file path from command line args if found */
	static std::string GetConfigPath(CmdlineParser& cp);

	/**
	 * Returns the a filesystem view to the global config directory
	 */
	static FilesystemView GetGlobalConfigFilesystem();

	/**
	 * Returns the filesystem view to the soundfont directory
	 * By default this is config/Soundfont
	 */
	static FilesystemView GetSoundfontFilesystem();

	/**
	 * Returns the filesystem view to the font directory
	 * By default this is config/Font
	 */
	static FilesystemView GetFontFilesystem();

	/**
	 * Returns a handle to the global config file for reading.
	 * The file is created if it does not exist.
	 *
	 * @return handle to the global file
	 */
	static Filesystem_Stream::InputStream GetGlobalConfigFileInput();

	/**
	 * Returns a handle to the global config file for writing.
	 * The file is created if it does not exist.
	 *
	 * @return handle to the global file
	 */
	static Filesystem_Stream::OutputStream GetGlobalConfigFileOutput();

	static Filesystem_Stream::OutputStream& GetLogFileOutput();

	static void CloseLogFile();

	/**
	 * Load configuration values from a stream;
	 *
	 * @param is stream to read from.
	 * @post values of this are updated with values found in the stream.
	 */
	void LoadFromStream(Filesystem_Stream::InputStream& is);

	/**
	 * Load configuration values from a command line arguments.
	 *
	 * @param cp the command line parser to use.
	 * @post values of this are updated with values found in command line args.
	 */
	void LoadFromArgs(CmdlineParser& cp);

	/**
	 * Writes our configuration to the given stream.
	 *
	 * @param os stream to write to
	 */
	void WriteToStream(Filesystem_Stream::OutputStream& os) const;
};

#endif
