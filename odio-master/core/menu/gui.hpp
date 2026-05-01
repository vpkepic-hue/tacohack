#pragma once
#include "../../dependencies/utilities/csgo.hpp"
#include "variables.hpp"
#include "menu.hpp"
#include <windows.h>
#include <iostream>
#include <cstdint>
#include <memory>
#include <vector>
#include <thread>
#include <chrono>
#include <array>
#include <fstream>
#include <istream>
#include <unordered_map>
#include <intrin.h>
#include <filesystem>
#include <minwindef.h>

namespace zg {


    inline color curcolor;

	inline int storedgroupboxscroll;
    inline int keybindcurrentstyle;

    inline uint32_t blocking;

	inline vec2_t pos;  
	inline vec2_t oldgbpos;

    inline vec2_t cursor;
    inline vec2_t cursor_corrected;

	inline float alpha;

	inline bool menu_should_drag = false;
	inline bool menu_should_move = false;
	inline bool spec_should_drag = false;
	inline bool spec_should_move = false;
	inline bool watermark_should_drag = false;
	inline bool watermark_should_move = false;

    inline bool disable_elements = false;

	inline int element_offset;

	inline int scrollvalue;
	inline int scrollamount = 0;

	void check_box(const std::string string, bool& value);
	void menu_movement(std::int32_t& x, std::int32_t& y, std::int32_t w, std::int32_t h);
	void spec_movement(std::int32_t& x, std::int32_t& y, std::int32_t w, std::int32_t h);
	void watermark_movement(std::int32_t& x, std::int32_t& y, std::int32_t w, std::int32_t h);
	bool tabbutton(std::int32_t x, std::int32_t y, std::int32_t w, std::int32_t h, const std::string string, std::int32_t tab);
	bool keypressed(const int key);
    bool keydown(const int key);
	void keybind(const std::string string, int& value, int& style);
    void slider_int(const std::string string, const int min, const int max, int& value);
	void begin_group_box(const int column);
    uint32_t hash(const char* str, uint32_t value = 0x811c9dc5);
    void setupinput();
    inline std::vector<std::string> items;
    void focus_elements();
    inline vec2_t elementfocuspos;
    void keybindfocus();
	void colorpicker_noA(const std::string string, float clr[3], int sub = 0);
    void colorpicker(const std::string string, float clr[4], int sub = 0);
    void colorpickerfocus();
    void combobox(const std::string string, std::vector<std::string> items, int& value);
    void comboboxfocus();
	void text(const std::string string,
			  LPD3DXFONT font = draw_list->fonts.main_font,
			  color text_color = color(100, 100, 100, zg::alpha),
			  bool centered = false,
			  int shadow = 1,
			  color shadow_color = color(0, 0, 0, zg::alpha)
	);
    void textinput(const std::string string, std::string& value, int max_length = 16);
    bool button(const std::string string, bool confirmation = false);
    void buttonfocus();
	void numberinput(const std::string string, int& value, int max_length);
	

    constexpr std::string_view keys_list[]{
                "None", "M1", "M2", "Break", "M3", "M4", "M5",
                "None", "Back", "Tab", "None", "None", "None", "Enter", "None", "None", "Shift",
                "Ctrl", "Alt", "Pause", "CAPS LOCK", "None", "None", "None", "None", "None", "None",
                "None", "None", "None", "None", "None", "Space", "PG UP", "PG DOWN", "Emd", "Home", "Left",
                "Up", "Right", "Down", "None", "Print", "None", "Print Screen", "Insert", "Delete", "None", "0", "1",
                "2", "3", "4", "5", "6", "7", "8", "9", "None", "None", "None", "None", "None", "None",
                "None", "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U",
                "V", "W", "X", "Y", "Z", "Windows", "Windows", "None", "None", "None", "NUM 0", "NUM 1",
                "NUM 2", "NUM 3", "NUM 4", "NUM 5", "NUM 6", "NUM 7", "NUM 8", "NUM 9", "*", "+", "_", "-", ".", "/", "F1", "F2", "F3",
                "F4", "F5", "F6", "F7", "F8", "F9", "F10", "F11", "F12", "F13", "F14", "F15", "F16", "F17", "F18", "F19", "F20", "F21",
                "F22", "F23", "F24", "None", "None", "None", "None", "None", "None", "None", "None",
                "NUM LOCK", "SCROLL LOCK", "None", "None", "None", "None", "None", "None", "None",
                "None", "None", "None", "None", "None", "None", "None", "SHIFT", "SHIFT", "CONTROL",
                "CONTROL", "Alt", "Alt", "None", "None", "None", "None", "None", "None", "None",
                "None", "None", "None", "Next Track", "Previous Track", "Stop", "Play/Pause", "None", "None",
                "None", "None", "None", "None", ";", "+", ",", "-", ".", "/?", "~", "None", "None",
                "None", "None", "None", "None", "None", "None", "None", "None", "None",
                "None", "None", "None", "None", "None", "None", "None", "None", "None",
                "None", "None", "None", "None", "None", "None", "[{", "\\|", "}]", "'\"", "None",
                "None", "None", "None", "None", "None", "None", "None", "None", "None",
                "None", "None", "None", "None", "None", "None", "None", "None", "None",
                "None", "None", "None", "None", "None", "None", "None", "None", "None",
                "None", "None"
    };

    struct key_code_info {
        int vk;

        char regular;
        char shift;
    };

    static key_code_info special_characters[22] = {
             {48,  '0',  ')'},
             {49,  '1',  '!'},
             {50,  '2',  '@'},
             {51,  '3',  '#'},
             {52,  '4',  '$'},
             {53,  '5',  '%'},
             {54,  '6',  '^'},
             {55,  '7',  '&'},
             {56,  '8',  '*'},
             {57,  '9',  '('},
             {32,  ' ',  ' '},
             {192, '`',  '~'},
             {189, '-',  '_'},
             {187, '=',  '+'},
             {219, '[',  '{'},
             {220, '\\', '|'},
             {221, ']',  '}'},
             {186, ';',  ':'},
             {222, '\'', '"'},
             {188, ',',  '<'},
             {190, '.',  '>'},
             {191, '/',  '?'}
    };

	static key_code_info numbers[10] = {
		 {48,  '0',  ')'},
		 {49,  '1',  '!'},
		 {50,  '2',  '@'},
		 {51,  '3',  '#'},
		 {52,  '4',  '$'},
		 {53,  '5',  '%'},
		 {54,  '6',  '^'},
		 {55,  '7',  '&'},
		 {56,  '8',  '*'},
		 {57,  '9',  '('},
	};

   inline int prevctrl;

    enum previousctrl : int {
        NONE,
        CHECKBOX,
        KEYBIND,
        COMBOBOX,
        MULTIBOX,
        SLIDER,
        COLORPICKER,
        COLORPICKER_NOA,
        BUTTON,
    };
};

inline color fromhsv(float h, float s, float v)
{
	float out_r; float out_g; float out_b;
	if (s == 0.0f)
	{
		out_r = out_g = out_b = v;
		color(out_r * 255, out_g * 255, out_b * 255);
	}

	h = fmodf(h, 1.0f) / (60.0f / 360.0f);
	int   i = (int)h;
	float f = h - (float)i;
	float p = v * (1.0f - s);
	float q = v * (1.0f - s * f);
	float t = v * (1.0f - s * (1.0f - f));

	switch (i)
	{
	case 0: out_r = v; out_g = t; out_b = p; break;
	case 1: out_r = q; out_g = v; out_b = p; break;
	case 2: out_r = p; out_g = v; out_b = t; break;
	case 3: out_r = p; out_g = q; out_b = v; break;
	case 4: out_r = t; out_g = p; out_b = v; break;
	case 5: default: out_r = v; out_g = p; out_b = q; break;
	}
	return color(out_r * 255, out_g * 255, out_b * 255);
}

inline float fromhsvtor(float h, float s, float v)
{
	float out_r; float out_g; float out_b;
	if (s == 0.0f)
	{
		out_r = out_g = out_b = v;
	}

	h = fmodf(h, 1.0f) / (60.0f / 360.0f);
	int   i = (int)h;
	float f = h - (float)i;
	float p = v * (1.0f - s);
	float q = v * (1.0f - s * f);
	float t = v * (1.0f - s * (1.0f - f));

	switch (i)
	{
	case 0: out_r = v; out_g = t; out_b = p; break;
	case 1: out_r = q; out_g = v; out_b = p; break;
	case 2: out_r = p; out_g = v; out_b = t; break;
	case 3: out_r = p; out_g = q; out_b = v; break;
	case 4: out_r = t; out_g = p; out_b = v; break;
	case 5: default: out_r = v; out_g = p; out_b = q; break;
	}
	return out_r;
}

inline float fromhsvtog(float h, float s, float v)
{
	float out_r; float out_g; float out_b;
	if (s == 0.0f)
	{
		out_r = out_g = out_b = v;
	}

	h = fmodf(h, 1.0f) / (60.0f / 360.0f);
	int   i = (int)h;
	float f = h - (float)i;
	float p = v * (1.0f - s);
	float q = v * (1.0f - s * f);
	float t = v * (1.0f - s * (1.0f - f));

	switch (i)
	{
	case 0: out_r = v; out_g = t; out_b = p; break;
	case 1: out_r = q; out_g = v; out_b = p; break;
	case 2: out_r = p; out_g = v; out_b = t; break;
	case 3: out_r = p; out_g = q; out_b = v; break;
	case 4: out_r = t; out_g = p; out_b = v; break;
	case 5: default: out_r = v; out_g = p; out_b = q; break;
	}
	return out_g;
}

inline float fromhsvtob(float h, float s, float v)
{
	float out_r; float out_g; float out_b;
	if (s == 0.0f)
	{
		out_r = out_g = out_b = v;
	}

	h = fmodf(h, 1.0f) / (60.0f / 360.0f);
	int   i = (int)h;
	float f = h - (float)i;
	float p = v * (1.0f - s);
	float q = v * (1.0f - s * f);
	float t = v * (1.0f - s * (1.0f - f));

	switch (i)
	{
	case 0: out_r = v; out_g = t; out_b = p; break;
	case 1: out_r = q; out_g = v; out_b = p; break;
	case 2: out_r = p; out_g = v; out_b = t; break;
	case 3: out_r = p; out_g = q; out_b = v; break;
	case 4: out_r = t; out_g = p; out_b = v; break;
	case 5: default: out_r = v; out_g = p; out_b = q; break;
	}
	return out_b;
}

inline float rgbtoh(float rr, float gg, float bb)
{
	const auto r = rr;
	const auto g = gg;
	const auto b = bb;

	auto h = 0.0f, s = 0.0f, v = 0.0f;

	const auto max = std::max < float >(r, std::max < float >(g, b));
	const auto min = std::min < float >(r, std::min < float >(g, b));

	v = max;

	if (max == 0.0f) {
		s = 0.0f;
		h = 0.0f;
	}
	else if (max - min == 0.0f) {
		s = 0.0f;
		h = 0.0f;
	}
	else {
		s = (max - min) / max;

		if (max == r) {
			h = 60.0f * ((g - b) / (max - min)) + 0.0f;
		}
		else if (max == g) {
			h = 60.0f * ((b - r) / (max - min)) + 120.0f;
		}
		else {
			h = 60.0f * ((r - g) / (max - min)) + 240.0f;
		}
	}

	if (h < 0.0f)
		h += 360.0f;

	return h / 2.0f / 180.f;
}

inline float rgbtos(float rr, float gg, float bb)
{
	const auto r = rr;
	const auto g = gg;
	const auto b = bb;

	auto h = 0.0f, s = 0.0f, v = 0.0f;

	const auto max = std::max < float >(r, std::max < float >(g, b));
	const auto min = std::min < float >(r, std::min < float >(g, b));

	v = max;

	if (max == 0.0f) {
		s = 0.0f;
		h = 0.0f;
	}
	else if (max - min == 0.0f) {
		s = 0.0f;
		h = 0.0f;
	}
	else {
		s = (max - min) / max;

		if (max == r) {
			h = 60.0f * ((g - b) / (max - min)) + 0.0f;
		}
		else if (max == g) {
			h = 60.0f * ((b - r) / (max - min)) + 120.0f;
		}
		else {
			h = 60.0f * ((r - g) / (max - min)) + 240.0f;
		}
	}

	if (h < 0.0f)
		h += 360.0f;

	return s;
}

inline float rgbtov(float rr, float gg, float bb)
{
	const auto r = rr;
	const auto g = gg;
	const auto b = bb;

	auto h = 0.0f, s = 0.0f, v = 0.0f;

	const auto max = std::max < float >(r, std::max < float >(g, b));
	const auto min = std::min < float >(r, std::min < float >(g, b));

	v = max;

	if (max == 0.0f) {
		s = 0.0f;
		h = 0.0f;
	}
	else if (max - min == 0.0f) {
		s = 0.0f;
		h = 0.0f;
	}
	else {
		s = (max - min) / max;

		if (max == r) {
			h = 60.0f * ((g - b) / (max - min)) + 0.0f;
		}
		else if (max == g) {
			h = 60.0f * ((b - r) / (max - min)) + 120.0f;
		}
		else {
			h = 60.0f * ((r - g) / (max - min)) + 240.0f;
		}
	}

	if (h < 0.0f)
		h += 360.0f;

	return v;
}
