#include "gui.hpp"

inline bool keystate[256];
inline bool prevkeystate[256];

uint32_t zg::hash(const char* str, const uint32_t value) {
	return *str ? zg::hash(str + 1, (value ^ *str) * 0x1000193ull) : value;
}

void zg::setupinput() {
	for (int i = 0; i < 256; i++) {
		prevkeystate[i] = keystate[i];
		keystate[i] = GetAsyncKeyState(i);
	}
}

bool zg::keypressed(const int key)
{
	return keystate[key] && !prevkeystate[key];
}

bool zg::keydown(const int key) {
	return keystate[key];
}

bool mouseinregion(const int x, const int y, const int w, const int h)
{
	return zg::cursor.x > x && zg::cursor.y > y && zg::cursor.x < w + x && zg::cursor.y < h + y;
}

bool zg::tabbutton(std::int32_t x, std::int32_t y, std::int32_t w, std::int32_t h, const std::string string, std::int32_t tab) {
	bool result = false;

	//drawing button
	draw_list->gradient_vertical_init(x, y, w, h, menu::current_tab == tab ? color(20, 20, 20, zg::alpha), color(40, 40, 40, zg::alpha) : color(25, 25, 25, zg::alpha), color(35, 35, 35, zg::alpha));
	
	//drawing text on button
	draw_list->text(x + w / 2, y + h / 2 - 7, draw_list->fonts.tahoma, string, menu::current_tab == tab ? color(255, 255, 255, zg::alpha) : color(100,100,100, zg::alpha), true, 1, color(0, 0, 0, zg::alpha));

	//check if mouse is in position and click
	if ((cursor.x > x && cursor.x < x + w && cursor.y > y && cursor.y < y + h) && zg::keypressed(VK_LBUTTON))
		result = true;

	return result;

}

void zg::check_box(const std::string string, bool& value) {

	int w = 10, h = 10;	
	//if (variables::menu::y + 48 + variables::menu::h - 50 < zg::pos.y || variables::menu::y + 48 > zg::pos.y)
	//	return;
	if ((cursor.x > zg::pos.x) && variables::menu::opened && (cursor.x < zg::pos.x + w + 2 + draw_list->get_text_width(string.c_str(), draw_list->fonts.main_font)) && (cursor.y > zg::pos.y) && (cursor.y < zg::pos.y + h) && zg::keypressed(VK_LBUTTON) && !zg::disable_elements)
		value = !value;
	//zg::pos.x, zg::pos.y, variables::menu::w / 2 - 5, variables::menu::h - 52

	//checkbox background
	draw_list->rect_fill_init(zg::pos.x, zg::pos.y, w, h, value ? color(200, 200, 200, zg::alpha) : color(40, 40, 40, zg::alpha));

	//checkbox label
	draw_list->text(zg::pos.x + w + 4, zg::pos.y - 1, draw_list->fonts.main_font, string, value ? color(200, 200, 200, zg::alpha) : color(100, 100, 100, zg::alpha), false, 1, color(0, 0, 0, zg::alpha));

	zg::pos.y += 13;
}

void zg::begin_group_box(const int column) {
	//positions for next groupboxs
	zg::oldgbpos.x = column ? variables::menu::w / 2 + 1 : 4;
	zg::pos.x = variables::menu::x + zg::oldgbpos.x ;
	zg::pos.y = variables::menu::y + 48;

	//groupbox background
	draw_list->rect_fill_init(zg::pos.x, zg::pos.y, variables::menu::w / 2 - 5, variables::menu::h - 52, color(25, 25, 25, zg::alpha));

	//groupbox outline
	draw_list->rect_init(zg::pos.x, zg::pos.y, variables::menu::w / 2 - 5, variables::menu::h - 52, color(45, 45, 45, zg::alpha));

	//position next elements
	zg::pos.x += 4;
	zg::pos.y += 4 + element_offset;
	/*if (scrollamount <= 0 && zg::scrollvalue > -1)
	{
		element_offset -= zg::scrollvalue * 23;
		scrollamount += zg::scrollvalue;
	}
	else if (scrollamount > 0)
	{
		element_offset -= zg::scrollvalue * 23;
		scrollamount += zg::scrollvalue;
	}
	if (zg::scrollvalue != 0) 
		zg::scrollvalue = 0;*/
}

void zg::menu_movement(std::int32_t& x, std::int32_t& y, std::int32_t w, std::int32_t h) {
	if (spec_should_drag || spec_should_move)
		return;

	if (watermark_should_drag || watermark_should_move)
		return;

	int screenx, screeny;
	interfaces::engine->get_screen_size(screenx, screeny);

	if (zg::prevctrl == KEYBIND || zg::prevctrl == MULTIBOX || zg::prevctrl == COMBOBOX || zg::prevctrl == COLORPICKER)
		return;

	if (GetAsyncKeyState(VK_LBUTTON) < 0 && variables::menu::opened && (cursor.x > x && cursor.x < x + w && cursor.y > y && cursor.y < y + h)) {
		menu_should_drag = true;

		if (!menu_should_move) {
			cursor_corrected.x = cursor.x - x;
			cursor_corrected.y = cursor.y - y;
			menu_should_move = true;
		}
	}

	int new_x, new_y;
	if (menu_should_drag) {
		new_x = cursor.x - cursor_corrected.x;
		new_y = cursor.y - cursor_corrected.y;

		if((0 <= new_x) && ((new_x + w) < screenx))
			x = new_x;

		if((0 <= new_y) && ((new_y + h) < screeny))
			y = new_y;
	}

	if (GetAsyncKeyState(VK_LBUTTON) == 0) {
		menu_should_drag = false;
		menu_should_move = false;
	}
}

void zg::spec_movement(std::int32_t& x, std::int32_t& y, std::int32_t w, std::int32_t h) {
	if (menu_should_drag || menu_should_move)
		return;

	int screenx, screeny;
	interfaces::engine->get_screen_size(screenx, screeny);

	if (zg::prevctrl == KEYBIND || zg::prevctrl == MULTIBOX || zg::prevctrl == COMBOBOX || zg::prevctrl == COLORPICKER)
		return;

	if (GetAsyncKeyState(VK_LBUTTON) < 0 && variables::menu::opened && (cursor.x > x && cursor.x < x + w && cursor.y > y && cursor.y < y + h)) {
		spec_should_drag = true;

		if (!spec_should_move) {
			cursor_corrected.x = cursor.x - x;
			cursor_corrected.y = cursor.y - y;
			spec_should_move = true;
		}
	}

	int new_x, new_y;
	if (spec_should_drag) {
		new_x = cursor.x - cursor_corrected.x;
		new_y = cursor.y - cursor_corrected.y;

		if((0 <= new_x) && ((new_x + w) <= screenx))
			x = new_x;

		if ((0 <= new_y) && ((new_y + h) <= screeny))
			y = new_y;
	}

	if (GetAsyncKeyState(VK_LBUTTON) == 0) {
		spec_should_drag = false;
		spec_should_move = false;
	}
}

void zg::watermark_movement(std::int32_t& x, std::int32_t& y, std::int32_t w, std::int32_t h) {
	if (menu_should_drag || menu_should_move)
		return;

	int screenx, screeny;
	interfaces::engine->get_screen_size(screenx, screeny);

	if (zg::prevctrl == KEYBIND || zg::prevctrl == MULTIBOX || zg::prevctrl == COMBOBOX || zg::prevctrl == COLORPICKER)
		return;

	if (GetAsyncKeyState(VK_RBUTTON) < 0 && variables::menu::opened && (cursor.x > x && cursor.x < x + w && cursor.y > y && cursor.y < y + h)) {
		watermark_should_drag = true;

		if (!watermark_should_move) {
			cursor_corrected.x = cursor.x - x;
			cursor_corrected.y = cursor.y - y;
			watermark_should_move = true;
		}
	}

	int new_x, new_y;
	if (watermark_should_drag) {
		new_x = cursor.x - cursor_corrected.x;
		new_y = cursor.y - cursor_corrected.y;

		if ((0 <= new_x) && ((new_x + w) <= screenx))
			x = new_x;

		if ((0 <= new_y) && ((new_y + h) <= screeny))
			y = new_y;
	}

	if (GetAsyncKeyState(VK_RBUTTON) == 0) {
		watermark_should_drag = false;
		watermark_should_move = false;
	}
}

void zg::slider_int(const std::string string, const int min, const int max, int& value) {
	zg::pos.x += 10;
	zg::pos.y += 12;

	const int control_width = 180;
	const int control_height = 9;
	

	if (const bool hovered = mouseinregion(zg::pos.x, zg::pos.y + 2, control_width, control_height); hovered && zg::keypressed(VK_LBUTTON)  && !zg::disable_elements && zg::blocking == 0) {
		zg::blocking = zg::hash(string.c_str());
	}
	else if (zg::keydown(VK_LBUTTON) && variables::menu::opened && zg::blocking == zg::hash(string.c_str())) {
		float value_unmapped = std::clamp(cursor.x - zg::pos.x, 0.0f, static_cast<float>(control_width));
		int value_mapped = static_cast<int>(value_unmapped / control_width * (max - min) + min);
		
		value = value_mapped;
	}
	else if (!zg::keydown(VK_LBUTTON) && zg::blocking == zg::hash(string.c_str())) {
		zg::blocking = 0;
	}

	const int dynamic_width = (static_cast<float>(value) - min) / (max - min) * control_width;

	std::string value_str = std::to_string(value);
	int text_width = draw_list->get_text_width(value_str.c_str(), draw_list->fonts.main_font);
	int text_height = draw_list->get_text_height(value_str.c_str(), draw_list->fonts.main_font);


	draw_list->rect_fill_init(zg::pos.x + 1, zg::pos.y + 1 + 2, control_width - 2, control_height - 2, color(25, 25, 25, zg::alpha));
	draw_list->rect_init(zg::pos.x, zg::pos.y + 2, control_width, control_height, color(60, 60, 60, zg::alpha));
	if (value > min)
		draw_list->rect_fill_init(zg::pos.x + 1, zg::pos.y + 1 + 2, static_cast<float>(dynamic_width), control_height - 2, color(200,200,200, zg::alpha));

	draw_list->text(zg::pos.x + 2, zg::pos.y - 13, draw_list->fonts.main_font, string + ": " + value_str, zg::blocking == zg::hash(string.c_str()) ? color(200, 200, 200, zg::alpha) : color(100, 100, 100, zg::alpha), false, 1, color(0, 0, 0, zg::alpha));

	zg::pos.x -= 10;
	zg::pos.y += 15;
}

void zg::keybind(const std::string string, int& value, int& style) {
	std::string yes3 = "[" + std::string(keys_list[value].data()) + "]";

	static std::vector<std::string> items = { ("Always On"), ("Hotkey"), ("Toggle") };

	zg::pos.y - 1;

	value = std::clamp(value, 0, 255);
	static int lol;
	const bool getkey = zg::blocking == zg::hash(string.c_str());
	const bool getstyle = lol == zg::hash(string.c_str());
	int textw = draw_list->get_text_width(getkey ? "[...]" : yes3.c_str(), draw_list->fonts.main_font);

	if (getstyle)
		zg::disable_elements = true;

	if ((cursor.x > zg::pos.x + variables::menu::w / 2 - 12 - textw && cursor.x < zg::pos.x + variables::menu::w / 2 - 12 && cursor.y > zg::pos.y - 14 && cursor.y < zg::pos.y - 14 + 10) && !disable_elements && zg::keypressed(VK_LBUTTON) && !getkey && !getstyle) {
		zg::blocking = zg::hash(string.c_str());
	}

	if ((cursor.x > zg::pos.x + variables::menu::w / 2 - 12 - textw && cursor.x < zg::pos.x + variables::menu::w / 2 - 12 && cursor.y > zg::pos.y - 14 && cursor.y < zg::pos.y - 14 + 10) && !disable_elements && zg::keypressed(VK_RBUTTON) && !getkey && !getstyle) {
		lol = zg::hash(string.c_str());
		zg::prevctrl = KEYBIND;
		zg::items.assign(items.begin(), items.end());
		zg::items = items;
		zg::elementfocuspos = { zg::pos.x , zg::pos.y };
	}

	else if (getkey && variables::menu::opened) {
		for (int i = 0; i < 256; i++) {
			if (zg::keypressed(i)) {
				if (keys_list[i] != "None")
					value = i;
				else
					value = 0;

				zg::blocking = 0;
				lol = 0;
			}
		}
	}
	//get keybind style
	else if (getstyle && variables::menu::opened)
	{
		for (int i = 0; i < items.size(); i++)
		{
			if (zg::keypressed(VK_LBUTTON) && mouseinregion(zg::pos.x + variables::menu::w / 2 - 12, zg::pos.y + (i * 15), 95, 20))
				style = i;
			zg::keybindcurrentstyle = style;
		}

		if (zg::keypressed(VK_LBUTTON) && !mouseinregion(zg::pos.x + variables::menu::w / 2 - 12, zg::pos.y + (items.size() * 15), 95, 20)) {
			zg::blocking = 0;
			lol = 0;
			zg::prevctrl = NONE;
		}
	}
	draw_list->text(zg::pos.x + variables::menu::w / 2 - 12 - textw, zg::pos.y - 14, draw_list->fonts.main_font, getkey ? "[...]" : yes3, getkey ? color(200,200,200, zg::alpha) : color(100,100,100, zg::alpha), false, 1, color(0,0,0, zg::alpha));
	zg::pos.y + 1;
}

void zg::keybindfocus() {
	if (zg::prevctrl == KEYBIND) {
		draw_list->rect_fill_init(zg::elementfocuspos.x + variables::menu::w / 2 - 12, zg::elementfocuspos.y, 95, (zg::items.size() * 15) + 1, color(25, 25, 25, zg::alpha));
		draw_list->rect_init(zg::elementfocuspos.x + variables::menu::w / 2 - 12, zg::elementfocuspos.y, 95, (zg::items.size() * 15) + 1, color(100, 100, 100, zg::alpha));
		for (int i = 0; i < zg::items.size(); i++) {
			draw_list->rect_init(zg::elementfocuspos.x + variables::menu::w / 2 - 12, zg::elementfocuspos.y, 95, i * 15, color(60, 60, 60, zg::alpha));
			draw_list->rect_init(zg::elementfocuspos.x + variables::menu::w / 2 - 12, zg::elementfocuspos.y, 95, (zg::items.size() * 15) + 1, color(100, 100, 100, zg::alpha));
			draw_list->text(zg::elementfocuspos.x + 4 + variables::menu::w / 2 - 12, zg::elementfocuspos.y + (i * 15) + 1, draw_list->fonts.main_font, zg::items.at(i), zg::keybindcurrentstyle == i ? color(255, 255, 255, zg::alpha) : color(100, 100, 100, zg::alpha), false, 1, color(0, 0, 0, zg::alpha));
		}
	}
}

float hue1;
color savedcolor = { 0, 0, 0, 255 };
float as_hh;
float as_ss;
float as_vv;
void zg::colorpicker_noA(const std::string string, float clr[3], int sub ) {
	const bool open = (zg::blocking == zg::hash(string.c_str()) && variables::menu::opened);
	static int hue_i, square_i;
	const bool gethue = hue_i == zg::hash(string.c_str());
	const bool getsquare = square_i == zg::hash(string.c_str());

	if (open)
		zg::disable_elements = true;

	zg::pos.x -= sub;

	if (mouseinregion(zg::pos.x + variables::menu::w / 2 - 33, zg::pos.y - 13, 20, 10) && !disable_elements && !open && zg::keypressed(VK_LBUTTON)) {
		zg::prevctrl = COLORPICKER_NOA;
		zg::blocking = zg::hash(string.c_str());
		zg::elementfocuspos = { zg::pos.x , zg::pos.y };
	}


	/*getting colors*/
	if (open && variables::menu::opened)
	{
		as_hh = rgbtoh(clr[0], clr[1], clr[2]);
		as_ss = rgbtos(clr[0], clr[1], clr[2]);
		as_vv = rgbtov(clr[0], clr[1], clr[2]);
		zg::curcolor = fromhsv(rgbtoh(clr[0], clr[1], clr[2]), 1, 1);
		hue1 = rgbtoh(clr[0], clr[1], clr[2]);
		savedcolor = color(clr[0] * 255, clr[1] * 255, clr[2] * 255);

		/*get which we should do*/
		if (!gethue && !getsquare && mouseinregion(zg::pos.x + variables::menu::w / 2 - 13 + 200 - 4 - 10 + 14, zg::pos.y + 1, 10, 192) && zg::keypressed(VK_LBUTTON))
			hue_i = zg::hash(string.c_str());
		else if (!gethue && !getsquare && mouseinregion(zg::pos.x + variables::menu::w / 2 - 9, zg::elementfocuspos.y + 1, 191, 192) && zg::keypressed(VK_LBUTTON))
			square_i = zg::hash(string.c_str());

		/*hue*/
		else if (gethue) {
			if (zg::keydown(VK_LBUTTON)) {
				float as_h = rgbtoh(clr[0], clr[1], clr[2]);
				float as_s = rgbtos(clr[0], clr[1], clr[2]);
				float as_v = rgbtov(clr[0], clr[1], clr[2]);

				as_h = std::clamp(float(cursor.y - zg::elementfocuspos.y) / float(192), 0.0f, 0.9999f);

				clr[0] = fromhsvtor(as_h, as_s, as_v);
				clr[1] = fromhsvtog(as_h, as_s, as_v);
				clr[2] = fromhsvtob(as_h, as_s, as_v);
			}
			else
				hue_i = 0;
		}

		/*gradient square*/
		else if (getsquare) {
			if (zg::keydown(VK_LBUTTON)) {
				float as_h = rgbtoh(clr[0], clr[1], clr[2]);
				float as_s = rgbtos(clr[0], clr[1], clr[2]);
				float as_v = rgbtov(clr[0], clr[1], clr[2]);

				as_s = std::clamp(float(cursor.x - (zg::pos.x + variables::menu::w / 2 - 9)) / float(191), 0.0001f, 1.0f);
				as_v = 1.0f - std::clamp(float(cursor.y - zg::elementfocuspos.y) / float(192), 0.f, 0.9999f);

				clr[0] = fromhsvtor(as_h, as_s, as_v);
				clr[1] = fromhsvtog(as_h, as_s, as_v);
				clr[2] = fromhsvtob(as_h, as_s, as_v);

			}
			else
				square_i = 0;
		}
	}

	/*reset*/
	if (zg::keypressed(VK_LBUTTON) && open && !mouseinregion(zg::elementfocuspos.x + variables::menu::w / 2 - 13, zg::elementfocuspos.y - 3, 229, 200))
	{
		zg::blocking = 0;
		hue_i = 0;
		square_i = 0;
		zg::prevctrl = NONE;
	}

	/*button drawing*/
	draw_list->rect_fill_init(zg::pos.x + variables::menu::w / 2 - 33, zg::pos.y - 13, 20, 10, color(0, 0, 0, zg::alpha));
	draw_list->rect_fill_init(zg::pos.x + variables::menu::w / 2 - 33, zg::pos.y - 13, 20, 10, color(clr[0] * 255, clr[1] * 255, clr[2] * 255, zg::alpha));
	draw_list->rect_init(zg::pos.x + variables::menu::w / 2 - 33, zg::pos.y - 13, 20, 10, color(45, 45, 45, zg::alpha));
	zg::pos.x += sub;
}
void zg::colorpicker(const std::string string, float clr[4], int sub ) {
	const bool open = (zg::blocking == zg::hash(string.c_str()) && variables::menu::opened);
	static int alpha_i, hue_i, square_i;
	const bool getalpha = alpha_i == zg::hash(string.c_str());
	const bool gethue = hue_i == zg::hash(string.c_str());
	const bool getsquare = square_i == zg::hash(string.c_str());

	if (open)
		zg::disable_elements = true;

	zg::pos.x -= sub;

	if (mouseinregion(zg::pos.x + variables::menu::w / 2 - 33, zg::pos.y - 13, 20, 10) && !disable_elements && !open && zg::keypressed(VK_LBUTTON)) {
		zg::prevctrl = COLORPICKER;
		zg::blocking = zg::hash(string.c_str());
		zg::elementfocuspos = { zg::pos.x , zg::pos.y };
	}


	/*getting colors*/
	if (open && variables::menu::opened)
	{
		as_hh = rgbtoh(clr[0], clr[1], clr[2]);
		as_ss = rgbtos(clr[0], clr[1], clr[2]);
		as_vv = rgbtov(clr[0], clr[1], clr[2]);
		zg::curcolor = fromhsv(rgbtoh(clr[0], clr[1], clr[2]), 1, 1);
		zg::curcolor.a = clr[3] * 192;
		hue1 = rgbtoh(clr[0], clr[1], clr[2]);
		savedcolor = color(clr[0] * 255, clr[1] * 255, clr[2] * 255);

		/*get which we should do*/
		if (!getalpha && !gethue && !getsquare && mouseinregion(zg::pos.x + variables::menu::w / 2 - 13 + 200 - 4 - 10 + 29, zg::pos.y + 1, 10, 192) && zg::keypressed(VK_LBUTTON))
			alpha_i = zg::hash(string.c_str());
		else if (!getalpha && !gethue && !getsquare && mouseinregion(zg::pos.x + variables::menu::w / 2 - 13 + 200 - 4 - 10 + 14, zg::pos.y + 1, 10, 192) && zg::keypressed(VK_LBUTTON))
			hue_i = zg::hash(string.c_str());
		else if (!getalpha && !gethue && !getsquare && mouseinregion(zg::pos.x + variables::menu::w / 2 - 9, zg::elementfocuspos.y + 1, 191, 192) && zg::keypressed(VK_LBUTTON))
			square_i = zg::hash(string.c_str());

		/*alpha*/
		if (getalpha)
		{
			if (zg::keydown(VK_LBUTTON)) {
				float value_unmapped = std::clamp(zg::pos.y + 192 - cursor.y, 0.0f, static_cast<float>(192));
				float value_mapped = static_cast<float>(value_unmapped / 192);

				clr[3] = value_mapped;

			}
			else
				alpha_i = 0;
		}

		/*hue*/
		else if (gethue) {
			if (zg::keydown(VK_LBUTTON)) {
				float as_h = rgbtoh(clr[0], clr[1], clr[2]);
				float as_s = rgbtos(clr[0], clr[1], clr[2]);
				float as_v = rgbtov(clr[0], clr[1], clr[2]);

				as_h = std::clamp(float(cursor.y - zg::elementfocuspos.y) / float(192), 0.0f, 0.9999f);

				clr[0] = fromhsvtor(as_h, as_s, as_v);
				clr[1] = fromhsvtog(as_h, as_s, as_v);
				clr[2] = fromhsvtob(as_h, as_s, as_v);
			}
			else
				hue_i = 0;
		}

		/*gradient square*/
		else if (getsquare) {
			if (zg::keydown(VK_LBUTTON)) {
				float as_h = rgbtoh(clr[0], clr[1], clr[2]);
				float as_s = rgbtos(clr[0], clr[1], clr[2]);
				float as_v = rgbtov(clr[0], clr[1], clr[2]);

				as_s = std::clamp(float(cursor.x - (zg::pos.x + variables::menu::w / 2 - 9)) / float(191), 0.0001f, 1.0f);
				as_v = 1.0f - std::clamp(float(cursor.y - zg::elementfocuspos.y) / float(192), 0.f, 0.9999f);

				clr[0] = fromhsvtor(as_h, as_s, as_v);
				clr[1] = fromhsvtog(as_h, as_s, as_v);
				clr[2] = fromhsvtob(as_h, as_s, as_v);

			}
			else
				square_i = 0;
		}
	}

	/*reset*/
	if (zg::keypressed(VK_LBUTTON) && open && !mouseinregion(zg::elementfocuspos.x + variables::menu::w / 2 - 13, zg::elementfocuspos.y - 3, 229, 200))
	{
		zg::blocking = 0;
		alpha_i = 0;
		hue_i = 0;
		square_i = 0;
		zg::prevctrl = NONE;
	}

	/*button drawing*/
	draw_list->rect_fill_init(zg::pos.x + variables::menu::w / 2 - 33, zg::pos.y - 13, 20, 10, color(0, 0, 0, zg::alpha));
	draw_list->rect_fill_init(zg::pos.x + variables::menu::w / 2 - 33, zg::pos.y - 13, 20, 10, color(clr[0] * 255, clr[1] * 255, clr[2] * 255, zg::alpha >= 0 && zg::alpha <= clr[3] * 255 ? zg::alpha : clr[3] * 255));
	draw_list->rect_init(zg::pos.x + variables::menu::w / 2 - 33, zg::pos.y - 13, 20, 10, color(45, 45, 45, zg::alpha));
	zg::pos.x += sub;
}

void zg::colorpickerfocus() {
	if (zg::prevctrl == COLORPICKER || zg::prevctrl == COLORPICKER_NOA) {
		/*background and border*/
		int width = (zg::prevctrl == COLORPICKER) ? /*with alpha slider*/ 229 : /*without alpha slider*/ 215;
		draw_list->rect_fill_init(zg::elementfocuspos.x + variables::menu::w / 2 - 13, zg::elementfocuspos.y - 3, width, 200, color(25, 25, 25, zg::alpha));
		draw_list->rect_init(zg::elementfocuspos.x + variables::menu::w / 2 - 13, zg::elementfocuspos.y - 3, width, 200, color(60, 60, 60, zg::alpha));

		/*hue colors*/
		const color hueColors[7] =
		{
		color(255, 0, 0, zg::alpha),
		color(255, 255, 0, zg::alpha),
		color(0, 255, 0, zg::alpha),
		color(0, 255, 255, zg::alpha),
		color(0, 0, 255, zg::alpha),
		color(255, 0, 255, zg::alpha),
		color(255, 0, 0, zg::alpha)
		};

		/* Render hue bar */
		for (auto i = 0; i < 6; ++i)
		{
			draw_list->gradient_vertical_init(zg::elementfocuspos.x + variables::menu::w / 2 - 13 + 200 - 19 - 10 + 29, zg::elementfocuspos.y - 3 + 4 + i * (197 / 6), 10, ((i + 1) * (197 / 6)) - (i * (197 / 6)), hueColors[i], hueColors[i + 1]);
		}

		/*alpha bar*/
		if(zg::prevctrl == COLORPICKER)
			draw_list->gradient_vertical_init(zg::elementfocuspos.x + variables::menu::w / 2 - 13 + 200 - 4 - 10 + 29, zg::elementfocuspos.y + 1, 10, 192, color(savedcolor.r, savedcolor.g, savedcolor.b, zg::alpha), color(0, 0, 0, zg::alpha));

		/* picker*/
		draw_list->gradient_horizontal_init(zg::elementfocuspos.x + variables::menu::w / 2 - 9, zg::elementfocuspos.y + 1, 191, 192, color(255, 255, 255, zg::alpha >= 0 && zg::alpha <= 255 ? zg::alpha : 255), color(zg::curcolor.r, zg::curcolor.g, zg::curcolor.b, zg::alpha >= 0 && zg::alpha <= 255 ? zg::alpha : 255));
		draw_list->gradient_vertical_init(zg::elementfocuspos.x + variables::menu::w / 2 - 9, zg::elementfocuspos.y + 1, 191, 192, color::black(0), color::black());

		/*outlines*/
		draw_list->rect_init(zg::elementfocuspos.x + variables::menu::w / 2 - 9, zg::elementfocuspos.y + 1, 191, 192, color(60, 60, 60, zg::alpha));
		if(zg::prevctrl == COLORPICKER)
			draw_list->rect_init(zg::elementfocuspos.x + variables::menu::w / 2 - 13 + 200 - 4 - 10 + 29, zg::elementfocuspos.y + 1, 10, 192, color(60, 60, 60, zg::alpha));
		draw_list->rect_init(zg::elementfocuspos.x + variables::menu::w / 2 - 13 + 200 - 4 - 10 + 14, zg::elementfocuspos.y + 1, 10, 192, color(60, 60, 60, zg::alpha));
		
		/*funcs for lines on sliders/square*/

		int xx = rgbtos(zg::curcolor.r, zg::curcolor.g, zg::curcolor.b) * 191;
		int yy = rgbtov(zg::curcolor.r, zg::curcolor.g, zg::curcolor.b) * 192;

		/*lines on sliders/squares*/
		if(zg::prevctrl == COLORPICKER)
			draw_list->line_init(zg::elementfocuspos.x + variables::menu::w / 2 - 13 + 200 - 4 - 10 + 28, zg::elementfocuspos.y + 192 - zg::curcolor.a + 1, zg::elementfocuspos.x + variables::menu::w / 2 - 13 + 200 - 4 - 10 + 28 + 13, zg::elementfocuspos.y + 192 - zg::curcolor.a + 1, color(255, 255, 255, zg::alpha));
		
		draw_list->line_init(zg::elementfocuspos.x + variables::menu::w / 2 - 13 + 200 - 19 - 10 + 28, zg::elementfocuspos.y + hue1 * (192) + 1, zg::elementfocuspos.x + variables::menu::w / 2 - 13 + 200 - 19 - 10 + 28 + 13, zg::elementfocuspos.y + hue1 * (192) + 1, color(255, 255, 255, zg::alpha));
		
		draw_list->rect_init(zg::elementfocuspos.x + variables::menu::w / 2 - 9 + xx, zg::elementfocuspos.x + variables::menu::w / 2 - 9 + yy, 2, 2, color(0, 0,0, zg::alpha));

		draw_list->rect_fill_init(zg::elementfocuspos.x + variables::menu::w / 2 - 11 + (as_ss * 191), zg::elementfocuspos.y + 191 - (as_vv * 192), 4, 4, color(0, 0, 0, zg::alpha));
		draw_list->rect_init(zg::elementfocuspos.x + variables::menu::w / 2 - 11 + (as_ss * 191), zg::elementfocuspos.y + 191 - (as_vv * 192), 4, 4, color(255, 255, 255, zg::alpha) );
	}
}

//arow function 
auto arrow = [](int x, int y, bool turn) {
	if (turn)
	{
		for (auto i = 10; i >= 4; --i) {
			auto offset = 10 - i;
			draw_list->line_init(x + offset, y + offset, x + offset + std::clamp(i - offset, 0, 10), y + offset, color(72, 72, 72, 255));
		}
	}
	else
	{
		draw_list->line_init(x + 4, y, x + 6, y, color(72, 72, 72, zg::alpha));
		draw_list->line_init(x + 3, y + 1, x + 7, y + 1, color(72, 72, 72, zg::alpha));
		draw_list->line_init(x + 2, y + 2, x + 8, y + 2, color(72, 72, 72, zg::alpha));
		draw_list->line_init(x + 1, y + 3, x + 9, y + 3, color(72, 72, 72, zg::alpha));
		draw_list->line_init(x, y + 4, x + 10, y + 4, color(72, 72, 72, zg::alpha));
	}
};
bool resetcombopos = true;
void zg::combobox(const std::string string, std::vector<std::string> items, int& value) {
	zg::pos.y += 1;
	static int lol;
	const bool active = lol == zg::hash(string.c_str());

	if (active)
		zg::disable_elements = true;

	value = std::clamp(value, 0, static_cast<int>(items.size()) - 1);

	if (resetcombopos)
	{
		storedgroupboxscroll = 0;
		resetcombopos = false;
	}

	if (mouseinregion(zg::pos.x, zg::pos.y, 120, 15) && !active && zg::keypressed(VK_LBUTTON) && !zg::disable_elements)
	{
		zg::elementfocuspos = { zg::pos.x , zg::pos.y };
		zg::items.assign(items.begin(), items.end());
		zg::items = items;
		zg::prevctrl = COMBOBOX;
		lol = zg::hash(string.c_str());
	}
	if (active) {
		if (items.size() <= 10) {
			for (int i = 1; i <= zg::items.size(); i++) {
				if (zg::keypressed(VK_LBUTTON) && !mouseinregion(zg::pos.x, zg::pos.y, 120, (items.size() * 15) + 15))
				{
					lol = 0;
					zg::prevctrl = NONE;
					resetcombopos = true;
				}
				if (mouseinregion(zg::pos.x, zg::pos.y + (i * 15), 120, 15) && zg::keypressed(VK_LBUTTON) && variables::menu::opened) {
					value = i - 1;
					lol = 0;
					zg::prevctrl = NONE;
					resetcombopos = true;
				}
			}
		}
		else
		{
			if (!(zg::storedgroupboxscroll == 0 && zg::scrollvalue < 0) && !(zg::storedgroupboxscroll == items.size() - 10 && zg::scrollvalue > 0))
			{
				zg::storedgroupboxscroll += zg::scrollvalue;
			}
			scrollvalue = 0;
			for (int i = zg::storedgroupboxscroll; i <= zg::storedgroupboxscroll + 10; i++) {
				if (zg::keypressed(VK_LBUTTON) && !mouseinregion(zg::pos.x, zg::pos.y, 120, (i * 15) + 15))
				{
					lol = 0;
					zg::prevctrl = NONE;
					resetcombopos = true;
				}
				if (!mouseinregion(zg::pos.x, zg::pos.y, 120 , 15))
				if (mouseinregion(zg::pos.x, zg::pos.y + ((i - zg::storedgroupboxscroll) * 15), 120, 15) && zg::keypressed(VK_LBUTTON) && variables::menu::opened) {
					value = zg::storedgroupboxscroll + (i - zg::storedgroupboxscroll - 1);
					lol = 0;
					zg::prevctrl = NONE;
					resetcombopos = true;
				}
			}
		}
	}


	draw_list->rect_fill_init(zg::pos.x, zg::pos.y, 120, 15, color(25, 25, 25, zg::alpha));
	draw_list->rect_init(zg::pos.x, zg::pos.y, 120, 15, active ? color(100, 100, 100, zg::alpha) : color(60, 60, 60, zg::alpha));
	draw_list->text(zg::pos.x + 4, zg::pos.y + 1, draw_list->fonts.main_font, items.at(value), active ? color(200, 200, 200, zg::alpha) : color(100, 100, 100, zg::alpha), false, 1, color(0, 0, 0, zg::alpha));
	draw_list->text(zg::pos.x + 124, zg::pos.y + 1, draw_list->fonts.main_font, string, active ? color(200, 200, 200, zg::alpha) : color(100, 100, 100, zg::alpha), false, 1, color(0, 0, 0, zg::alpha));


	if (active) {
		zg::disable_elements = true;
		arrow(zg::pos.x + 107, zg::pos.y + 6, false);
	}
	else {
		arrow(zg::pos.x + 107, zg::pos.y + 6, true);
	}
	zg::pos.y += 19;
}

void zg::comboboxfocus() {
	if (zg::prevctrl == COMBOBOX)
	{
		if (items.size() <= 10) {
			for (int i = 1; i <= items.size(); i++) {
				draw_list->rect_fill_init(zg::elementfocuspos.x, zg::elementfocuspos.y + (i * 15), 120, 15, color(25, 25, 25, zg::alpha));
				draw_list->rect_init(zg::elementfocuspos.x, zg::elementfocuspos.y + (i * 15), 120, 15, color(60, 60, 60, zg::alpha));
				draw_list->rect_init(zg::elementfocuspos.x, zg::elementfocuspos.y, 120, items.size() * 15 + 15, color(100, 100, 100, zg::alpha));
				draw_list->text(zg::elementfocuspos.x + 4, zg::elementfocuspos.y + (i * 15) + 1, draw_list->fonts.main_font, zg::items.at(i - 1), color(100, 100, 100, zg::alpha), false, 1, color(0, 0, 0, zg::alpha));
			}
		}
		else
		{
			for (int i = 1; i <= 10; i++) {
				draw_list->rect_fill_init(zg::elementfocuspos.x, zg::elementfocuspos.y + (i * 15), 120, 15, color(25, 25, 25, zg::alpha));
				draw_list->rect_init(zg::elementfocuspos.x, zg::elementfocuspos.y + (i * 15), 120, 15, color(60, 60, 60, zg::alpha));
				draw_list->rect_init(zg::elementfocuspos.x, zg::elementfocuspos.y, 120, i * 15 + 15, color(100, 100, 100, zg::alpha));
				draw_list->text(zg::elementfocuspos.x + 4, zg::elementfocuspos.y + (i * 15) + 1, draw_list->fonts.main_font, zg::items.at(zg::storedgroupboxscroll + i - 1), color(100, 100, 100, zg::alpha), false, 1, color(0, 0, 0, zg::alpha));

			}
				//draw_list->rect_init(zg::elementfocuspos.x + 120, (zg::elementfocuspos.y + 15) + ((1.85 * zg::storedgroupboxscroll) * ( 115 / (items.size() - 5))), 0, 115 / (items.size() - 5), color(255, 255, 255));
		}
	}
}

void zg::text(const std::string string, LPD3DXFONT font, color text_color, bool centered, int shadow, color shadow_color) {
	int h = draw_list->get_text_height(string.c_str(), font);
	int padding = 2;
	draw_list->text(zg::pos.x, zg::pos.y + padding, font, string, text_color, centered, shadow, shadow_color);
	zg::pos.y += h + padding * 2;
}

void zg::textinput(const std::string string, std::string& value, int max_length) {
	const bool active = zg::blocking == zg::hash(string.c_str());

	if (mouseinregion(zg::pos.x, zg::pos.y, 120, 15) && !disable_elements  && zg::keypressed(VK_LBUTTON))
	{
		zg::blocking = zg::hash(string.c_str());
	}
	else if (active) {
		if (zg::keypressed(VK_ESCAPE) || zg::keypressed(VK_RETURN) || (!mouseinregion(zg::pos.x, zg::pos.y, 120, 15) && zg::keypressed(VK_LBUTTON)))
			zg::blocking = 0;
		else if (zg::keypressed(VK_BACK) && !value.empty())
			value.pop_back();
		else if (value.length() < max_length) {
			for (int i = 32; i <= 222; i++) {
				if ((i > 32 && i < 48) || (i > 57 && i < 65) || (i > 90 && i < 186))
					continue;

				if (i > 57 && i <= 90) {
					if (zg::keypressed(i))
						value += zg::keydown(VK_SHIFT) ? static_cast<char>(i) : static_cast<char>(i + 32);
				}
				else {
					if (zg::keypressed(i)) {
						for (int j = 0; j < sizeof(special_characters); j++) {
							if (special_characters[j].vk == i)
								value += zg::keydown(VK_SHIFT) ? special_characters[j].shift : special_characters[j].regular;
						}
					}
				}
			}
		}
	}
	std::string max_str = "";
	for (int i = 0; i < max_length; i++) {
		max_str += "W";
	}
	int w = draw_list->get_text_width(max_str.c_str(), draw_list->fonts.main_font);
	draw_list->rect_fill_init(zg::pos.x, zg::pos.y, 180, 15, color(25, 25, 25, zg::alpha));
	draw_list->rect_init(zg::pos.x, zg::pos.y, 180, 15, active ? color(100, 100, 100, zg::alpha) : color(60, 60, 60, zg::alpha));
	draw_list->text(zg::pos.x + 4, zg::pos.y + 1, draw_list->fonts.main_font, value, active ? color(200, 200, 200, zg::alpha) : color(100, 100, 100, zg::alpha), false, 1, color(0, 0, 0, zg::alpha));
	draw_list->text(zg::pos.x + 180 + 4, zg::pos.y + 1, draw_list->fonts.main_font, string, active ? color(200, 200, 200, zg::alpha) : color(100, 100, 100, zg::alpha), false, 1, color(0, 0, 0, zg::alpha));


	zg::pos.y += 19;
}

void zg::numberinput(const std::string string, int& value, int max_length) {
	const bool active = zg::blocking == zg::hash(string.c_str());
	std::string value_ = std::to_string(value);
	if (value_.empty())
	{
		value = 0;
		value_ = " ";
	}
	if (mouseinregion(zg::pos.x, zg::pos.y, 120, 15) && !disable_elements && zg::keypressed(VK_LBUTTON))
	{
		zg::blocking = zg::hash(string.c_str());
	}
	else if (active) {
		if (zg::keypressed(VK_ESCAPE) || zg::keypressed(VK_RETURN) || (!mouseinregion(zg::pos.x, zg::pos.y, 120, 15) && zg::keypressed(VK_LBUTTON)))
			zg::blocking = 0;
		else if (zg::keypressed(VK_BACK) && !value_.empty()) {
			value_.pop_back();
			value = value_.empty() ? 0 : std::stoi(value_);
		}
		else if (value_.length() < max_length) {
			for (int i = 32; i <= 222; i++) {
				if ((i > 32 && i < 48) || (i > 57 && i < 65) || (i > 90 && i < 186))
					continue;

				if (zg::keypressed(i)) {
					for (int j = 0; j < sizeof(numbers); j++) {
						if (special_characters[j].vk == i)
							value = std::stoi(value_ += special_characters[j].regular);
					}
				}
			}
		}
	}
	draw_list->rect_fill_init(zg::pos.x, zg::pos.y, 120, 15, color(25, 25, 25, zg::alpha));
	draw_list->rect_init(zg::pos.x, zg::pos.y, 120, 15, active ? color(100, 100, 100, zg::alpha) : color(60, 60, 60, zg::alpha));
	draw_list->text(zg::pos.x + 4, zg::pos.y + 1, draw_list->fonts.main_font, value == 0 ? "" : std::to_string(value), active ? color(200, 200, 200, zg::alpha) : color(100, 100, 100, zg::alpha), false, 1, color(0, 0, 0, zg::alpha));
	draw_list->text(zg::pos.x + 124, zg::pos.y + 1, draw_list->fonts.main_font, string, active ? color(200, 200, 200, zg::alpha) : color(100, 100, 100, zg::alpha), false, 1, color(0, 0, 0, zg::alpha));


	zg::pos.y += 19;
}

bool zg::button(const std::string string, bool confirmation) {
	bool result = false;
	static int lol;
	const bool active = lol == zg::hash(string.c_str());

	if (mouseinregion(zg::pos.x, zg::pos.y, 254, 15) && !zg::disable_elements && zg::keypressed(VK_LBUTTON)){
		zg::elementfocuspos = { zg::pos.x , zg::pos.y };
		if (!confirmation)
			result = true;
		else {
			lol = zg::hash(string.c_str());
			zg::prevctrl = BUTTON;
		}
	}

	//drawing button
	draw_list->rect_fill_init(zg::pos.x, zg::pos.y, 254, 15, color(25, 25, 25, zg::alpha));
	draw_list->rect_init(zg::pos.x, zg::pos.y, 254, 15, result || active ? color(100, 100, 100, zg::alpha) : color(60, 60, 60, zg::alpha));
	draw_list->text(zg::pos.x + 127, zg::pos.y + 1, draw_list->fonts.main_font, string, result || active ? color(200, 200, 200, zg::alpha) : color(100, 100, 100, zg::alpha), true, 1, color(0, 0, 0, zg::alpha));

	if (active)
	{
		zg::disable_elements = true;

		if (mouseinregion(zg::elementfocuspos.x, zg::elementfocuspos.y + 15, 254, 15) && zg::keypressed(VK_LBUTTON)) {
			result = true;
			prevctrl = NONE;
			lol = 0;
		}

		if (!mouseinregion(zg::elementfocuspos.x, zg::elementfocuspos.y + 15, 254, 15) && zg::keypressed(VK_LBUTTON)) {
			prevctrl = NONE;
			lol = 0;
		}	
	}

	zg::pos.y += 19;
	return result;
}

void zg::buttonfocus() {

	if (zg::prevctrl == BUTTON)
	{
		draw_list->rect_fill_init(zg::elementfocuspos.x, zg::elementfocuspos.y + 15, 254, 15, color(25, 25, 25, zg::alpha));
		draw_list->rect_init(zg::elementfocuspos.x, zg::elementfocuspos.y + 15, 254, 15, color(100, 100, 100, zg::alpha));
		draw_list->text(zg::elementfocuspos.x + 127, zg::elementfocuspos.y + 16, draw_list->fonts.main_font, "Confirm", color(255, 0, 0, zg::alpha), true, 1, color(0, 0, 0, zg::alpha));
	}
}

void zg::focus_elements() {
	zg::keybindfocus();
	zg::colorpickerfocus();
	zg::comboboxfocus();
	zg::buttonfocus();
}	