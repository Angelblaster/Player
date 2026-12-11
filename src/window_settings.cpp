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
#include <sstream>
#include <utility>
#include "game_map.h"
#include "input.h"
#include "text.h"
#include "window_settings.h"
#include "game_config.h"
#include "game_system.h"
#include "input_buttons.h"
#include "keys.h"
#include "output.h"
#include "baseui.h"
#include "bitmap.h"
#include "player.h"
#include "system.h"
#include "audio.h"
#include "audio_midi.h"
#include "audio_generic_midiout.h"

#ifdef __EMSCRIPTEN__
#  include "platform/emscripten/interface.h"
#endif

class MenuItem final : public ConfigParam<std::string_view> {
public:
	explicit MenuItem(std::string_view name, std::string_view description, std::string_view value) :
		ConfigParam<std::string_view>(name, description, "", "", value) {
	}
};

Window_Settings::Window_Settings(int ix, int iy, int iwidth, int iheight) :
	Window_Selectable(ix, iy, iwidth, iheight) {
	column_max = 1;
}

void Window_Settings::DrawOption(int index) {
	Rect rect = GetItemRect(index);
	contents->ClearRect(rect);

	auto& option = GetFrame().options[index];

	bool enabled = bool(option.action);
	Font::SystemColor color = enabled ? option.color : Font::ColorDisabled;

	contents->TextDraw(rect, color, option.text);
	contents->TextDraw(rect, color, option.value_text, Text::AlignRight);
}

Window_Settings::StackFrame& Window_Settings::GetFrame(int n) {
	auto i = stack_index - n;
	assert(i >= 0 && i < static_cast<int>(stack.size()));
	return stack[i];
}

const Window_Settings::StackFrame& Window_Settings::GetFrame(int n) const {
	auto i = stack_index - n;
	assert(i >= 0 && i < static_cast<int>(stack.size()));
	return stack[i];
}

void Window_Settings::Push(UiMode ui, int arg) {
	SavePosition();

	++stack_index;
	assert(stack_index < static_cast<int>(stack.size()));
	stack[stack_index] = { ui, arg, 0, 0, {}};

	Refresh();
	RestorePosition();
}

void Window_Settings::Pop() {
	SavePosition();
	--stack_index;
	assert(stack_index >= 0);

	Refresh();
	RestorePosition();
}

void Window_Settings::SavePosition() {
	auto mode = GetFrame().uimode;
	if (mode != eNone) {
		auto& mem = memory[mode - 1];
		mem.index = index;
		mem.top_row = GetTopRow();
	}
}

void Window_Settings::RestorePosition() {
	auto mode = GetFrame().uimode;
	if (mode != eNone) {
		auto& mem = memory[mode - 1];
		index = mem.index;
		SetTopRow(mem.top_row);
	}
}

Window_Settings::UiMode Window_Settings::GetMode() const {
	return GetFrame().uimode;
}

void Window_Settings::Refresh() {
	GetFrame().options.clear();

	switch (GetFrame().uimode) {
		case eNone:
		case eMain:
			break;
		case eInput:
			RefreshInput();
			break;
		case eVideo:
			RefreshVideo();
			break;
		case eAudio:
			RefreshAudio();
			break;
		case eAudioMidi:
			RefreshAudioMidi();
			break;
		case eAudioSoundfont:
			RefreshAudioSoundfont();
			break;
		case eEngine:
			RefreshEngine();
			break;
		case eEngineFont1:
			RefreshEngineFont(false);
			break;
		case eEngineFont2:
			RefreshEngineFont(true);
			break;
		case eLicense:
			RefreshLicense();
			break;
		case eInputButtonCategory:
			RefreshButtonCategory();
			break;
		case eInputListButtonsGame:
		case eInputListButtonsEngine:
		case eInputListButtonsDeveloper:
			RefreshButtonList();
			break;
		default:
			break;
	}

	SetItemMax(GetFrame().options.size());

	if (GetFrame().uimode == eNone || GetFrame().options.empty()) {
		SetIndex(-1);
	}

	CreateContents();

	contents->Clear();

	for (int i = 0; i < item_max; ++i) {
		DrawOption(i);
	}
}

void Window_Settings::UpdateHelp() {
	if (index >= 0 && index < static_cast<int>(GetFrame().options.size())) {
		help_window->SetText(GetFrame().options[index].help);
		if (help_window2) {
			help_window2->SetText(GetFrame().options[index].help2);
			help_window2->SetVisible(!GetFrame().options[index].help2.empty());
		}
	} else {
		help_window->SetText("");
		if (help_window2) {
			help_window2->SetVisible(false);
		}
	}
}

template <typename Param, typename Action>
void Window_Settings::AddOption(const Param& param,
	Action&& action)
{
	if (!param.IsOptionVisible()) {
		return;
	}
	Option opt;
	opt.text = ToString(param.GetName());
	opt.help = ToString(param.GetDescription());
	opt.value_text = param.ValueToString();
	opt.mode = eOptionNone;
	if (!param.IsLocked()) {
		opt.action = std::forward<Action>(action);
	}
	GetFrame().options.push_back(std::move(opt));
}

template <typename T, typename Action>
void Window_Settings::AddOption(const RangeConfigParam<T>& param,
		Action&& action
	) {
	if (!param.IsOptionVisible()) {
		return;
	}
	Option opt;
	opt.text = ToString(param.GetName());
	opt.help = ToString(param.GetDescription());
	opt.value_text = param.ValueToString();
	opt.mode = eOptionRangeInput;
	opt.current_value = static_cast<int>(param.Get());
	opt.original_value = opt.current_value;
	opt.min_value = param.GetMin();
	opt.max_value = param.GetMax();
	if (!param.IsLocked()) {
		opt.action = std::forward<Action>(action);
	}
	GetFrame().options.push_back(std::move(opt));
}

template <typename T, typename Action, size_t S>
void Window_Settings::AddOption(const EnumConfigParam<T, S>& param,
			Action&& action
	) {
	if (!param.IsOptionVisible()) {
		return;
	}
	Option opt;
	opt.text = ToString(param.GetName());
	opt.help = ToString(param.GetDescription());
	opt.value_text = param.ValueToString();
	opt.mode = eOptionPicker;
	opt.current_value = static_cast<int>(param.Get());
	opt.original_value = opt.current_value;
	int idx = 0;
	for (auto& s: param.GetValues()) {
		if (param.IsValid(static_cast<T>(idx))) {
			opt.options_text.push_back(ToString(s));
			opt.options_index.push_back(idx);
		}
		++idx;
	}

	idx = 0;
	for (auto& s: param.GetDescriptions()) {
		if (param.IsValid(static_cast<T>(idx))) {
			opt.options_help.push_back(ToString(s));
		}
		++idx;
	}
	if (!param.IsLocked()) {
		opt.action = std::forward<Action>(action);
	}
	GetFrame().options.push_back(std::move(opt));
}

void Window_Settings::RefreshVideo() {
	auto cfg = DisplayUi->GetConfig();

	AddOption(cfg.renderer,	[](){});
	AddOption(cfg.fullscreen, [](){ DisplayUi->ToggleFullscreen(); });
	AddOption(cfg.window_zoom, [](){ DisplayUi->ToggleZoom(); });
	AddOption(cfg.fps, [this](){ DisplayUi->SetShowFps(static_cast<ConfigEnum::ShowFps>(GetCurrentOption().current_value)); });
	AddOption(cfg.vsync, [](){ DisplayUi->ToggleVsync(); });
	AddOption(cfg.fps_limit, [this](){ DisplayUi->SetFrameLimit(GetCurrentOption().current_value); });
	AddOption(cfg.stretch, []() { DisplayUi->ToggleStretch(); });
	AddOption(cfg.scaling_mode, [this](){ DisplayUi->SetScalingMode(static_cast<ConfigEnum::ScalingMode>(GetCurrentOption().current_value)); });
	AddOption(cfg.pause_when_focus_lost, [cfg]() mutable { DisplayUi->SetPauseWhenFocusLost(cfg.pause_when_focus_lost.Toggle()); });
	AddOption(cfg.touch_ui, [](){ DisplayUi->ToggleTouchUi(); });
	AddOption(cfg.game_resolution, [this]() { DisplayUi->SetGameResolution(static_cast<ConfigEnum::GameResolution>(GetCurrentOption().current_value)); });
	AddOption(cfg.screen_scale, [this](){ DisplayUi->SetScreenScale(GetCurrentOption().current_value); });
}

void Window_Settings::RefreshAudio() {
	auto cfg = Audio().GetConfig();

	AddOption(cfg.music_volume, [this](){ Audio().BGM_SetGlobalVolume(GetCurrentOption().current_value); });
	AddOption(cfg.sound_volume, [this](){ Audio().SE_SetGlobalVolume(GetCurrentOption().current_value); });
	if (cfg.fluidsynth_midi.IsOptionVisible() || cfg.wildmidi_midi.IsOptionVisible() || cfg.native_midi.IsOptionVisible() || cfg.fmmidi_midi.IsOptionVisible()) {
		AddOption(MenuItem("MIDI 드라이버", "MIDI 재생 방식을 설정합니다", ""), [this]() { Push(eAudioMidi); });
	}
	AddOption(cfg.soundfont, [this](){ Push(eAudioSoundfont); });
}

void Window_Settings::RefreshAudioMidi() {
	auto cfg = Audio().GetConfig();

	bool used = false;

	if (cfg.fluidsynth_midi.IsOptionVisible()) {
		AddOption(cfg.fluidsynth_midi, []() { Audio().SetFluidsynthEnabled(Audio().GetConfig().fluidsynth_midi.Toggle()); });
		if (!MidiDecoder::CheckFluidsynth(GetFrame().options.back().help2)) {
			GetFrame().options.back().text += " [작동 안 함]";
			GetFrame().options.back().color = Font::ColorKnockout;
		} else if (cfg.fluidsynth_midi.Get()) {
			GetFrame().options.back().text += " [사용 중]";
			used = true;
		}
	}

	if (cfg.wildmidi_midi.IsOptionVisible()) {
		AddOption(cfg.wildmidi_midi, []() { Audio().SetWildMidiEnabled(Audio().GetConfig().wildmidi_midi.Toggle()); });
		if (!MidiDecoder::CheckWildMidi(GetFrame().options.back().help2)) {
			GetFrame().options.back().text += " [작동 안 함]";
			GetFrame().options.back().color = Font::ColorKnockout;
		} else if (cfg.wildmidi_midi.Get() && !used) {
			GetFrame().options.back().text += " [사용 중]";
			used = true;
		}
	}

	if (cfg.native_midi.IsOptionVisible()) {
		AddOption(cfg.native_midi, []() { Audio().SetNativeMidiEnabled(Audio().GetConfig().native_midi.Toggle()); });
		auto midi_out = Audio().CreateAndGetMidiOut();
		if (!midi_out || !midi_out->IsInitialized(GetFrame().options.back().help2)) {
			GetFrame().options.back().text += " [작동 안 함]";
			GetFrame().options.back().color = Font::ColorKnockout;
		} else if (cfg.native_midi.Get() && !used) {
			GetFrame().options.back().text += " [사용 중]";
			used = true;
		}
	}

	if (cfg.fmmidi_midi.IsOptionVisible()) {
		AddOption(cfg.fmmidi_midi, []() {});
		if (!used) {
			GetFrame().options.back().text += " [사용 중]";
		}
	}

	AddOption(MenuItem("> 안내 <", "켜져 있고 작동하는 항목 중 맨 위의 것으로 MIDI를 재생합니다", ""), [](){});
	GetFrame().options.back().help2 = "변경 사항은 새 MIDI 파일을 재생할 때 적용됩니다";
}

void Window_Settings::RefreshAudioSoundfont() {
	auto fs = Game_Config::GetSoundfontFilesystem();

	if (!fs) {
		Pop();
	}

	fs.ClearCache();

	auto acfg = Audio().GetConfig();
	AddOption(MenuItem("<자동 감지>", "알맞은 사운드폰트를 자동으로 찾습니다", acfg.soundfont.Get().empty() ? "[x]" : ""), [this]() {
		Audio().SetFluidsynthSoundfont({});
		Pop();
	});

	auto list = fs.ListDirectory();
	assert(list);

	std::string sf_lower = Utils::LowerCase(Audio().GetFluidsynthSoundfont());
	for (const auto& item: *list) {
		if (item.second.type == DirectoryTree::FileType::Regular && (EndsWith(item.first, ".sf2") || EndsWith(item.first, ".soundfont"))) {
			AddOption(MenuItem(item.second.name, "이 사운드폰트를 사용합니다", EndsWith(sf_lower, item.first) ? "[x]" : ""), [this, fs, item]() {
				Audio().SetFluidsynthSoundfont(FileFinder::MakePath(fs.GetFullPath(), item.second.name));
				Pop();
			});
		}
	}

	for (auto& opt: GetFrame().options) {
		opt.help2 = "변경 사항은 새 MIDI 파일을 재생할 때 적용됩니다";
	}

#ifdef __EMSCRIPTEN__
	AddOption(MenuItem("<Upload Soundfont>", "Provide a soundfont from your system", ""), [fs]() { Emscripten_Interface::UploadSoundfont(); });
#elif defined(SUPPORT_FILE_BROWSER)
	AddOption(MenuItem("<사운드폰트 폴더 열기>", "파일 탐색기에서 사운드폰트 폴더를 엽니다", ""), [fs]() { DisplayUi->OpenURL(fs.GetFullPath()); });
#endif
}

#ifdef __clang__
// FIXME: Binding &cfg in the lambdas below is not needed and generates a warning in clang but MSVC requires it
#pragma clang diagnostic ignored "-Wunused-lambda-capture"
#endif

void Window_Settings::RefreshEngine() {
	auto& cfg = Player::player_config;
	cfg.Hide();

	AddOption(cfg.font1, [this, &cfg]() {
		font_size.Set(cfg.font1_size.Get());
		Push(eEngineFont1);
		GetFrame().scratch = -1;
	});
	if (cfg.font1.IsOptionVisible()) {
		if (cfg.font1.IsLocked()) {
			GetFrame().options.back().help = "이 게임은 자체 글꼴을 사용합니다";
		}
		if (Main_Data::game_system->GetFontId() == lcf::rpg::System::Font_gothic) {
			GetFrame().options.back().text += " [사용 중]";
		}
	}

	AddOption(cfg.font2, [this, &cfg]() {
		font_size.Set(cfg.font2_size.Get());
		Push(eEngineFont2);
		GetFrame().scratch = -1;
	});
	if (cfg.font2.IsOptionVisible()) {
		if (cfg.font2.IsLocked()) {
			GetFrame().options.back().help = "이 게임은 자체 글꼴을 사용합니다";
		}
		if (Main_Data::game_system->GetFontId() == lcf::rpg::System::Font_mincho) {
			GetFrame().options.back().text += " [사용 중]";
		}
	}

	AddOption(cfg.show_startup_logos, [this, &cfg](){ cfg.show_startup_logos.Set(static_cast<ConfigEnum::StartupLogos>(GetCurrentOption().current_value)); });
	AddOption(cfg.settings_autosave, [&cfg](){ cfg.settings_autosave.Toggle(); });
	AddOption(cfg.settings_in_title, [&cfg](){ cfg.settings_in_title.Toggle(); });
	AddOption(cfg.settings_in_menu, [&cfg](){ cfg.settings_in_menu.Toggle(); });
	AddOption(cfg.lang_select_on_start, [this, &cfg]() { cfg.lang_select_on_start.Set(static_cast<ConfigEnum::StartupLangSelect>(GetCurrentOption().current_value)); });
	AddOption(cfg.lang_select_in_title, [&cfg](){ cfg.lang_select_in_title.Toggle(); });
	AddOption(cfg.log_enabled, [&cfg]() { cfg.log_enabled.Toggle(); });
	AddOption(cfg.screenshot_scale, [this, &cfg](){ cfg.screenshot_scale.Set(GetCurrentOption().current_value); });

	GetFrame().options.back().help2 = fmt::format("스크린샷 크기: {}x{}",
		Player::screen_width * cfg.screenshot_scale.Get(), Player::screen_height * cfg.screenshot_scale.Get());

	auto fmt_sample_name = [](bool is_auto_screenshot) {
		auto name = Output::GetScreenshotName(is_auto_screenshot);
		if (Player::player_config.screenshot_timestamp.Get()) {
			return name + ".png";
		}
		return name + "_0.png";
	};

	AddOption(cfg.screenshot_timestamp, [this, &cfg]() { cfg.screenshot_timestamp.Toggle(); });
	GetFrame().options.back().help2 = fmt::format("예시 이름: {}", fmt_sample_name(false));

	AddOption(cfg.automatic_screenshots, [&cfg]() { cfg.automatic_screenshots.Toggle(); });
	if (Player::player_config.automatic_screenshots.Get()) {
		GetFrame().options.back().help2 = fmt::format("예시 이름: {}", fmt_sample_name(true));
	}
	AddOption(cfg.automatic_screenshots_interval, [this, &cfg]() { cfg.automatic_screenshots_interval.Set(GetCurrentOption().current_value); });
}

void Window_Settings::RefreshEngineFont(bool mincho) {
	auto fs = Game_Config::GetFontFilesystem();

	if (!fs) {
		Pop();
	}

	fs.ClearCache();

	auto& cfg = Player::player_config;

	auto& setting = mincho ? cfg.font2 : cfg.font1;

	auto set_help2 = [this]() {
		GetFrame().options.back().help2 = ToString(sample_text.GetDescriptions()[static_cast<int>(sample_text.Get())]);
	};

	AddOption(MenuItem("<내장 글꼴>", "내장 픽셀 글꼴을 사용합니다", setting.Get().empty() ? "[x]" : ""), [this, &setting, mincho]() {
		Font::SetDefault(nullptr, mincho);
		setting.Set("");
		Pop();
	});
	set_help2();

	std::string font_lower = Utils::LowerCase(Font::Default(mincho)->GetName());

	auto list = fs.ListDirectory();
	assert(list);
	for (const auto& item: *list) {
		bool is_font = std::any_of(FileFinder::FONTS_TYPES.begin(), FileFinder::FONTS_TYPES.end(), [&item](const auto& ext) {
			return EndsWith(item.first, ext);
		});

		if (item.second.type == DirectoryTree::FileType::Regular && is_font) {
			AddOption(MenuItem(item.second.name, "이 글꼴을 사용합니다", EndsWith(font_lower, item.first) ? "[x]" : ""), [=, &cfg, &setting]() mutable {
				if (Input::IsTriggered(Input::LEFT) || Input::IsRepeated(Input::LEFT)) {
					if (font_size.Get() == font_size.GetMin()) {
						font_size.Set(font_size.GetMax());
					} else {
						font_size.Set(font_size.Get() - 1);
					}
					return;
				} else if (Input::IsTriggered(Input::RIGHT) || Input::IsRepeated(Input::RIGHT)) {
					if (font_size.Get() == font_size.GetMax()) {
						font_size.Set(font_size.GetMin());
					} else {
						font_size.Set(font_size.Get() + 1);
					}
					return;
				}

				auto is = fs.OpenInputStream(item.second.name);
				if (is) {
					auto font = Font::CreateFtFont(std::move(is), font_size.Get(), false, false);
					if (font) {
						setting.Set(FileFinder::MakePath(fs.GetFullPath(), item.second.name));
						auto& setting_size = mincho ? cfg.font2_size : cfg.font1_size;
						setting_size.Set(font->GetCurrentStyle().size);
						Font::SetDefault(font, mincho);
						Pop();
					}
				}
			});
			set_help2();
		}
	}

	/*AddOption(font_size, [this]() mutable {
		font_size.Set(GetCurrentOption().current_value);
	});*/

	AddOption(sample_text, [this]() {
		sample_text.Set(static_cast<SampleText>(GetCurrentOption().current_value));
	});
	set_help2();

#ifdef __EMSCRIPTEN__
	AddOption(MenuItem("<Upload Font>", "Provide a font from your system", ""), [fs]() { Emscripten_Interface::UploadFont(); });
#elif defined(SUPPORT_FILE_BROWSER)
	AddOption(MenuItem("<글꼴 폴더 열기>", "파일 탐색기에서 글꼴 폴더를 엽니다", ""), [fs]() { DisplayUi->OpenURL(fs.GetFullPath()); });
#endif
}

void Window_Settings::RefreshLicense() {
	AddOption(MenuItem("EasyRPG Player", "지금 사용 중인 엔진입니다 :)", "GPLv3+"), [this](){
		Push(eAbout);
	});
	AddOption(MenuItem("liblcf", "RPG 만들기 2000/2003 및 EasyRPG 프로젝트를 처리합니다", "MIT"), [](){});
	AddOption(MenuItem("libpng", "PNG 이미지 파일 읽기/쓰기", "zlib"), [](){});
	AddOption(MenuItem("zlib", "ZIP 압축 파일과 PNG 이미지에 쓰이는 deflate 구현", "zlib"), [](){});
	AddOption(MenuItem("Pixman", "픽셀 처리 라이브러리", "MIT"), [](){});
	AddOption(MenuItem("fmtlib", "텍스트 서식 라이브러리", "BSD"), [](){});
	// No way to detect them - Used by liblcf
	AddOption(MenuItem("expat", "XML 파서", "MIT"), [](){});
	AddOption(MenuItem("ICU", "유니코드 라이브러리", "ICU"), [](){});
#if USE_SDL == 1
	AddOption(MenuItem("SDL1", "그래픽, 오디오, 입력 등을 위한 추상화 계층", "LGPLv2.1+"), [](){});
#elif USE_SDL == 2
	AddOption(MenuItem("SDL2", "그래픽, 오디오, 입력 등을 위한 추상화 계층", "zlib"), [](){});
#elif USE_SDL == 3
	AddOption(MenuItem("SDL3", "그래픽, 오디오, 입력 등을 위한 추상화 계층", "zlib"), [](){});
#endif
#ifdef HAVE_FREETYPE
	AddOption(MenuItem("Freetype", "글꼴 해석 및 래스터화 라이브러리", "Freetype"), [](){});
#endif
#ifdef HAVE_HARFBUZZ
	AddOption(MenuItem("Harfbuzz", "텍스트 셰이핑 엔진", "MIT"), [](){});
#endif
#ifdef SUPPORT_AUDIO
	// Always shown because the Midi synth is compiled in
	AddOption(MenuItem("FmMidi", "MIDI 파일 파서 및 야마하 YM2608 FM 신시사이저", "BSD"), [](){});
#ifdef HAVE_LIBMPG123
	AddOption(MenuItem("mpg123", "MPEG 오디오 레이어 1, 2, 3 디코더", "LGPLv2.1+"), [](){});
#endif
#ifdef HAVE_LIBSNDFILE
	AddOption(MenuItem("libsndfile", "샘플링 오디오 데이터(WAV) 디코더", "LGPLv2.1+"), [](){});
#endif
#ifdef HAVE_OGGVORBIS
	AddOption(MenuItem("ogg", "Ogg 컨테이너 형식 라이브러리", "BSD"), [](){});
	AddOption(MenuItem("vorbis", "자유 오디오 코덱 Ogg Vorbis 디코더", "BSD"), [](){});
#endif
#ifdef HAVE_TREMOR
	AddOption(MenuItem("tremor", "자유 오디오 형식 Ogg Vorbis 디코더", "BSD"), [](){});
#endif
#ifdef HAVE_OPUS
	AddOption(MenuItem("opus", "자유 오디오 코덱 OPUS 디코더", "BSD"), [](){});
#endif
#ifdef HAVE_LIBWILDMIDI
	AddOption(MenuItem("WildMidi", "MIDI 신시사이저", "LGPLv3+"), [](){});
#endif
#ifdef HAVE_FLUIDSYNTH
	AddOption(MenuItem("FluidSynth", "SoundFont 2를 지원하는 MIDI 신시사이저", "LGPLv2.1+"), [](){});
#endif
#ifdef HAVE_FLUIDLITE
	AddOption(MenuItem("FluidLite", "SoundFont 2를 지원하는 MIDI 신시사이저 (경량판)", "LGPLv2.1+"), [](){});
#endif
#ifdef HAVE_XMP
	AddOption(MenuItem("xmp-lite", "모듈(MOD, S3M, XM, IT) 신시사이저", "MIT"), [](){});
#endif
#ifdef HAVE_LIBSPEEXDSP
	AddOption(MenuItem("speexdsp", "오디오 리샘플러", "BSD"), [](){});
#endif
#ifdef HAVE_LIBSAMPLERATE
	AddOption(MenuItem("samplerate", "오디오 리샘플러", "BSD"), [](){});
#endif
#ifdef WANT_DRWAV
	AddOption(MenuItem("dr_wav", "샘플링 오디오 데이터(WAV) 디코더", "MIT-0"), [](){});
#endif
#ifdef HAVE_ALSA
	AddOption(MenuItem("ALSA", "리눅스 사운드 지원 (MIDI 재생에 사용)", "LGPL2.1+"), [](){});
#endif
#endif
#ifdef HAVE_LHASA
	AddOption(MenuItem("lhasa", "LHA(.lzh) 압축 파일 해석", "ISC"), [](){});
#endif
#ifdef HAVE_NLOHMANN_JSON
	AddOption(MenuItem("nlohmann_json", "JSON 파일 처리", "MIT"), [](){});
#endif
#ifdef WANT_FONT_BAEKMUK
	AddOption(MenuItem("Baekmuk", "한국어 글꼴 모음", "Baekmuk"), [](){});
#endif
	AddOption(MenuItem("Shinonome", "일본어 글꼴 모음", "Public Domain"), [](){});
	AddOption(MenuItem("ttyp0", "ttyp0 글꼴 모음", "ttyp0"), [](){});
#ifdef WANT_FONT_WQY
	AddOption(MenuItem("WenQuanYi", "WenQuanYi 글꼴 모음 (CJK)", "GPLv2+ with FE"), [](){});
#endif
#ifdef __EMSCRIPTEN__
	AddOption(MenuItem("Teenyicons", "작고 단순한 1px 아이콘", "MIT"), [](){});
#endif
}

void Window_Settings::RefreshInput() {
	Game_ConfigInput& cfg = Input::GetInputSource()->GetConfig();

	AddOption(MenuItem("키/버튼 설정", "키 설정을 변경합니다", ""),
		[this]() { Push(eInputButtonCategory); });
	AddOption(cfg.gamepad_swap_ab_and_xy, [&cfg](){ cfg.gamepad_swap_ab_and_xy.Toggle(); Input::ResetTriggerKeys(); });
	AddOption(cfg.gamepad_swap_analog, [&cfg](){ cfg.gamepad_swap_analog.Toggle(); Input::ResetTriggerKeys(); });
	AddOption(cfg.gamepad_swap_dpad_with_buttons, [&cfg](){ cfg.gamepad_swap_dpad_with_buttons.Toggle(); Input::ResetTriggerKeys(); });
	AddOption(cfg.speed_modifier_a, [this, &cfg](){ cfg.speed_modifier_a.Set(GetCurrentOption().current_value); });
	AddOption(cfg.speed_modifier_b, [this, &cfg](){ cfg.speed_modifier_b.Set(GetCurrentOption().current_value); });
}

void Window_Settings::RefreshButtonCategory() {
	AddOption(MenuItem("게임", "게임에서 사용하는 버튼", ""),
		[this]() { Push(eInputListButtonsGame, 0); });
	AddOption(MenuItem("엔진", "엔진 기능에 쓰는 버튼", ""),
		[this]() { Push(eInputListButtonsEngine, 1); });
	AddOption(MenuItem("개발자", "개발자에게 유용한 버튼", ""),
		[this]() { Push(eInputListButtonsDeveloper, 2); });
}

void Window_Settings::RefreshButtonList() {
	auto& mappings = Input::GetInputSource()->GetButtonMappings();
	auto custom_names = Input::GetInputKeyNames();

	std::vector<Input::InputButton> buttons;
	switch (GetFrame().arg) {
		case 0:
			buttons = {	Input::UP, Input::DOWN, Input::LEFT, Input::RIGHT, Input::DECISION, Input::CANCEL, Input::SHIFT,
				Input::N0, Input::N1, Input::N2, Input::N3, Input::N4, Input::N5, Input::N6, Input::N7, Input::N8, Input::N9,
				Input::PLUS, Input::MINUS, Input::MULTIPLY, Input::DIVIDE, Input::PERIOD, Input::MOUSE_LEFT,
				Input::MOUSE_MIDDLE, Input::MOUSE_RIGHT, Input::SCROLL_UP, Input::SCROLL_DOWN };
			break;
		case 1:
			buttons = {Input::SETTINGS_MENU, Input::TOGGLE_FPS, Input::TOGGLE_FULLSCREEN, Input::TOGGLE_ZOOM,
				Input::TAKE_SCREENSHOT, Input::RESET, Input::FAST_FORWARD_A, Input::FAST_FORWARD_B,
				Input::PAGE_UP, Input::PAGE_DOWN };
			break;
		case 2:
			buttons = {	Input::DEBUG_MENU, Input::DEBUG_THROUGH, Input::DEBUG_SAVE, Input::DEBUG_ABORT_EVENT,
				Input::DEBUG_MESSAGE_FAST_FORWARD, Input::SHOW_LOG };
			break;
	}

	for (auto b: buttons) {
		auto button = static_cast<Input::InputButton>(b);

		std::string name = Input::kInputButtonDisplayNames.tag(button);

		std::string help = Input::kInputButtonHelp.tag(button);
		std::string value;

		// Append as many buttons as fit on the screen, then add ...
		int contents_w = GetContents()->width();
		int name_size = Text::GetSize(*Font::Default(), name).width;
		int value_size = 0;

		for (auto ki = mappings.LowerBound(button); ki != mappings.end() && ki->first == button; ++ki) {
			auto custom_name = std::find_if(custom_names.begin(), custom_names.end(), [&](auto& key_pair) {
				return key_pair.first == ki->second;
			});

			std::string cur_value;
			if (custom_name != custom_names.end()) {
				cur_value = custom_name->second;
			} else {
				cur_value = Input::Keys::kInputKeyNames.tag(ki->second);
			}

			int cur_value_size = Text::GetSize(*Font::Default(), cur_value + ",").width;

			if (value.empty()) {
				value = cur_value;
			} else if (name_size + value_size + cur_value_size + 24 > contents_w) {
				value += ",…";
				break;
			} else {
				value += "," + cur_value;
			}

			value_size += cur_value_size;
		}

		switch (button) {
			case Input::FAST_FORWARD_A: {
				Game_ConfigInput& cfg = Input::GetInputSource()->GetConfig();
				help = fmt::format(help, cfg.speed_modifier_a.Get());
				break;
			}
			case Input::FAST_FORWARD_B: {
				Game_ConfigInput& cfg = Input::GetInputSource()->GetConfig();
				help = fmt::format(help, cfg.speed_modifier_b.Get());
				break;
			}
			default:
				break;
		}

		auto param = MenuItem(name, help, value);
		AddOption(param,
				[this, button](){
				Push(eInputButtonOption, static_cast<int>(button));
			});
	}
}
