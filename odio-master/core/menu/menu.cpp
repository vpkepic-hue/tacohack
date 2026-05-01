#include "menu.hpp"
#include "../config/config.h"

std::vector<std::string>hah = { "None" };
std::vector<std::string>healthstyle = { "Bar", "Text Only" };
std::vector<std::string>indstyle = { {"Only Speed"}, {"Show Pre for Time"}, {"Always Show Pre"} };
std::vector<std::string>watermark_alt_type = { {"Interium"}, {"Odio"}, {"Iwebz"} };
//std::vector < std::string> knifetypes = { {"T Knife"}, {"CT Knife" }, {"Bayonet"},{"M9 Bayonet"},{"Karambit"} ,{"Bowie"} ,{"Butterfly"} ,{"Falchion Knife"} ,{"Flip Knife"} ,{"Gut Knife"} ,{"Huntsman Knife"} ,{"Shadow Daggers"} ,{"Navaja Knife"} ,{"Stiletto"}, {"Talon Knife"} , {"Ursus"} , {"Canis"}, {"Outdoor"}, {"Cord"}, {"Skeleton Knife"}, {"Classic"} };
std::vector<std::string>hitsoundstyle = { "Area Switch Press", "Money Collect", "Beep"};
std::vector < std::string>knifetypes = { "Default","Bayonet","M9 Bayonet","Karambit","Bowie","Butterfly","Falchion","Flip","Gut","Huntsman","Shadow-Daggers","Navaja","Stiletto","Talon","Ursus"};
std::vector<std::string>hitboxes = {"Head", "Neck", "Chest", "Pelvis", };
std::vector<std::string>weapons = { "Pistol", "Heavy Pistol", "Shotgun", "Heavy", "SMG" , "Rifle" , "Sniper" , "Auto Sniper" };
std::vector<std::string>skyboxes={"None","Tibet","Baggage","Italy","Aztec","Vertigo","Daylight","Daylight2","Clouds","Clouds2","Gray","Clear","Canals","Cobblestone","Assault","Cloudsdark","Night","Night2","Nightflat","Dusty","Rainy"};
std::vector<std::string>font_flags = { "Drop Shadow", "Outline", "None", "Anti Alias" };
std::vector<std::string>backtrack_chams_materials = {"Solid", "Flat", "Darude", "Starblur", "TimeWarp", "Custom"};
std::vector<std::string>speccapitalization = {"Default", "Lowercase", "Uppercase"};

//todo: Please move all this shit to skinchanger, its fucking irelevant. -edwn
struct hud_weapons_t {
	std::int32_t* get_weapon_count() {
		return reinterpret_cast<std::int32_t*>(std::uintptr_t(this) + 0x80);
	}
};

template<class T>
static T* find_hud_element(const char* name) {
	static auto fn = *reinterpret_cast<DWORD**>(utilities::pattern_scan("client.dll", "B9 ? ? ? ? E8 ? ? ? ? 8B 5D 08") + 0x1);

	static auto find_hud_element = reinterpret_cast<DWORD(__thiscall*)(void*, const char*)>(utilities::pattern_scan("client.dll", "55 8B EC 53 8B 5D 08 56 57 8B F9 33 F6 39"));
	return (T*)find_hud_element(fn, name);
}

void force_update() {
	static auto fn = reinterpret_cast<std::int32_t(__thiscall*)(void*, std::int32_t)>(utilities::pattern_scan("client.dll", "55 8B EC 83 E4 C0 83 EC 3C A1"));

	auto element = find_hud_element<std::uintptr_t*>(("CCSGO_HudWeaponSelection"));

	auto hud_weapons = reinterpret_cast<hud_weapons_t*>(std::uintptr_t(element) - 0xA0);
	if (hud_weapons == nullptr)
		return;

	if (!*hud_weapons->get_weapon_count())
		return;

	for (std::int32_t i = 0; i < *hud_weapons->get_weapon_count(); i++)
		i = fn(hud_weapons, i);

	interfaces::clientstate->full_update();
}

int weapon_selection = 0;
int saved_blocking;
bool save;
int lololo23;
void menu::render() {

	zg::setupinput();

	//toggling
	if (zg::keypressed(VK_INSERT))
		variables::menu::opened = !variables::menu::opened;

	//variables
	static int savedtab;
	static float malpha = 0.0f;

	//disable input
	interfaces::inputsystem->enable_input(!variables::menu::opened);

	if (!variables::menu::opened && save) {
		saved_blocking = zg::blocking;
		zg::blocking = 0;
		save = false;
	}
	else if (!save && variables::menu::opened) {
		zg::blocking = saved_blocking;
		save = true;
	}

	//fading
	zg::alpha = malpha * 255.0f;
	if (!variables::menu::opened)
	{

		malpha -= (1.0f / 0.3f) * interfaces::globals->frame_time;
		//zg::alpha = malpha;
		if (malpha <= 0.01f)
		{
			malpha = 0.0f;
			return;
		}
	}
	else
	{
		malpha += (1.0f / 0.3f) * interfaces::globals->frame_time;
		if (malpha >= 0.9f)
			malpha = 1.0f;
	}

	/*menu title*/
	title_height = draw_list->get_text_height("Odio", draw_list->fonts.main_font);
	int title_padding = 4;

	/*drawing menu*/
	// title rect
	draw_list->rect_fill_init(variables::menu::x, variables::menu::y - title_height - (2 * title_padding), variables::menu::w, title_height + (2 * title_padding), color(25, 25, 25, zg::alpha));
	// border for title
	draw_list->rect_init(variables::menu::x + 1, variables::menu::y - title_height - (2 * title_padding), variables::menu::w - 2, title_height + (2 * title_padding) - 3, color(50, 50, 50, zg::alpha));
	// title text
	draw_list->text(variables::menu::x + (2 * title_padding), variables::menu::y - title_height - title_padding, draw_list->fonts.main_font, "Odio", color(255, 255, 255, zg::alpha), false);
	
	// main rect
	draw_list->rect_fill_init(variables::menu::x, variables::menu::y, variables::menu::w, variables::menu::h, color(20, 20, 20, zg::alpha));
	// border for tabs
	draw_list->rect_init(variables::menu::x + 1, variables::menu::y + 1, variables::menu::w - 2, tabs_height, color(50, 50, 50, zg::alpha));
	// border for body
	draw_list->rect_init(variables::menu::x + 1, variables::menu::y + 1, variables::menu::w - 2, variables::menu::h - 2, color(50, 50, 50, zg::alpha));

	// color line
	color title_line_clr = color(config::get().main_clr[0] * 255, config::get().main_clr[1] * 255, config::get().main_clr[2] * 255, zg::alpha);
	draw_list->rect_fill_init(variables::menu::x + 1, variables::menu::y - 2, variables::menu::w - 2, 2, title_line_clr);
	// border around line
	draw_list->rect_init(variables::menu::x + 1, variables::menu::y - 2, variables::menu::w - 2, 2, color(20, 20, 20, zg::alpha));

	/*buttons for tabs*/
	if (zg::tabbutton(variables::menu::x + 4, variables::menu::y + 4, 104, 39, "Aimbot", 0))
		current_tab = 0;
	if (zg::tabbutton(variables::menu::x + 104 + 4 + 2, variables::menu::y + 4, 104, 39, "Visuals", 1))
		current_tab = 1;
	if (zg::tabbutton(variables::menu::x + 208 + 4 + 4, variables::menu::y + 4, 104, 39, "Movement", 2))
		current_tab = 2;
	if (zg::tabbutton(variables::menu::x + 312 + 4 + 6, variables::menu::y + 4, 104, 39, "Misc", 3))
		current_tab = 3;
	if (zg::tabbutton(variables::menu::x + 416 + 4 + 8, variables::menu::y + 4, 104, 39, "Config", 4))
		current_tab = 4;

	switch (current_tab)
	{
	// aimbot
	case 0:
		/*1*/
		zg::begin_group_box(0);
		zg::check_box("Aimbot", config::get().aimbot);
		if (config::get().aimbot) {
			zg::keybind("aimbot_key", config::get().aimbot_key, config::get().aimbot_key_s);
		}
		zg::combobox("Weapon", weapons, weapon_selection);
		switch (weapon_selection)
		{
		case 0:
			zg::combobox("Hitbox", hitboxes, config::get().pistol_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().pistol_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().pistol_smoothing);
			zg::check_box("Autowall", config::get().pistol_autowall);
			if (config::get().pistol_autowall) {
				zg::slider_int("Autowall Min Dmg", 1, 100, config::get().pistol_autowall_dmg);
			}
			break;
		case 1:
			zg::combobox("Hitbox", hitboxes, config::get().heavy_pistol_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().heavy_pistol_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().heavy_pistol_smoothing);
			zg::check_box("Autowall", config::get().heavy_pistol_autowall);
			if (config::get().heavy_pistol_autowall) {
				zg::slider_int("Autowall Min Dmg", 1, 100, config::get().heavy_pistol_autowall_dmg);
			}
			break;
		case 2:
			zg::combobox("Hitbox", hitboxes, config::get().shotgun_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().shotgun_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().shotgun_smoothing);
			zg::check_box("Autowall", config::get().shotgun_autowall);
			if (config::get().shotgun_autowall) {
				zg::slider_int("Autowall Min Dmg", 1, 100, config::get().shotgun_autowall_dmg);
			}
			break;
		case 3:
			zg::combobox("Hitbox", hitboxes, config::get().heavy_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().heavy_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().heavy_smoothing);
			zg::check_box("Autowall", config::get().heavy_autowall);
			if (config::get().heavy_autowall) {	
				zg::slider_int("Autowall Min Dmg", 1, 100, config::get().heavy_autowall_dmg);
			}
			break;
		case 4:
			zg::combobox("Hitbox", hitboxes, config::get().smg_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().smg_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().smg_smoothing);
			zg::check_box("Autowall", config::get().smg_autowall);
			if (config::get().smg_autowall) {
				zg::slider_int("Autowall Min Dmg", 1, 100, config::get().smg_autowall_dmg);
			}
			break;
		case 5:
			zg::combobox("Hitbox", hitboxes, config::get().rifle_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().rifle_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().rifle_smoothing);
			zg::check_box("Autowall", config::get().rifle_autowall);
			if (config::get().rifle_autowall) {
				zg::slider_int("Autowall Min Dmg", 1, 100, config::get().rifle_autowall_dmg);
			}
			break;
		case 6:
			zg::combobox("Hitbox", hitboxes, config::get().sniper_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().sniper_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().sniper_smoothing);
			zg::check_box("Autowall", config::get().sniper_autowall);
			if (config::get().sniper_autowall) {
				zg::slider_int("Autowall Min Dmg", 1, 100, config::get().sniper_autowall_dmg);
			}
			break;
		case 7:
			zg::combobox("Hitbox", hitboxes, config::get().autosniper_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().autosniper_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().autosniper_smoothing);
			zg::check_box("Autowall", config::get().autosniper_autowall);
			if (config::get().autosniper_autowall) {
				zg::slider_int("Autowall Min Dmg", 1, 100, config::get().autosniper_autowall_dmg);
			}
			break;
		}
		/*2*/
		zg::begin_group_box(1);
		zg::check_box("RCS", config::get().rcs);
		zg::check_box("Silent Aim", config::get().aimbot_silent);
		zg::check_box("Non Sticky", config::get().non_sticky_aimbot);
		zg::check_box("Backtrack", config::get().backtrack);
		if (config::get().backtrack) {
			zg::slider_int("Backtrack Time", 1, 12, config::get().backtrack_time);
		}
		break;

	// visuals
	case 1:
		/*1*/
		zg::begin_group_box(0);
		zg::check_box("Name Esp", config::get().nameesp);
		if (config::get().nameesp) {
			zg::colorpicker("nameespclr", config::get().nameesp_clr);
		}
		zg::check_box("Box Esp", config::get().boxesp);
		if (config::get().boxesp) {
			zg::colorpicker("boxespclr", config::get().boxesp_clr);
			zg::combobox("Esp Style", {"Full", "Corner"}, config::get().esp_style);
			if (config::get().esp_style == 1) {
				zg::slider_int("Corner Size", 1, 10, config::get().esp_corner_size);
			}
		}
		zg::check_box("Health Esp", config::get().healthesp);
		if (config::get().healthesp) {
			zg::combobox("Health Esp Style", healthstyle, config::get().healthesp_s);
		}
		zg::check_box("Weapon Esp", config::get().weaponesp);
		zg::check_box("Bone Esp", config::get().boneesp);
		zg::check_box("Glow", config::get().glow);
		if (config::get().glow) {
			zg::colorpicker("glowclr", config::get().glow_visible_clr);
		}	
			zg::check_box("Invisible Glow", config::get().invisibleglow);
		if (config::get().invisibleglow) {
			zg::colorpicker("invisglowclr", config::get().glow_invisible_clr);
		}
		zg::check_box("Visible Chams", config::get().visible_chams);
			if (config::get().visible_chams) {
		zg::colorpicker("visiblechamsclr", config::get().visible_chams_clr);
		}
		zg::check_box("Invisible Chams", config::get().invisible_chams);
			if (config::get().invisible_chams) {
		zg::colorpicker("invisiblechamsclr", config::get().invisible_chams_clr);
		}
		zg::check_box("Backtrack Chams", config::get().backtrack_chams);
		if (config::get().backtrack_chams) {
			zg::colorpicker("backtrackcahmsclr1", config::get().backtrack_chams_clr2);
			zg::colorpicker("backtrackcahmsclr2", config::get().backtrack_chams_clr1, 22);
			zg::combobox("Backtrack Chams Material", backtrack_chams_materials, config::get().backtrack_chams_material);
			if(config::get().backtrack_chams_material == (backtrack_chams_materials.size() - 1))
				zg::textinput("Custom Material", config::get().backtrack_chams_custom, 64);
		}


		zg::begin_group_box(1);
		zg::check_box("Wireframe Smoke", config::get().nosmoke);
		zg::check_box("Remove Sky", config::get().skyremoval);
		zg::check_box("Remove Post-Process", config::get().postprocessremoval);
		zg::check_box("Remove Bloom", config::get().bloomremoval);
		zg::check_box("Remove Shadows", config::get().shadowremoval);
		zg::check_box("Remove Sway Scale", config::get().swayscaleremoval);
		zg::check_box("Force Crosshair", config::get().force_crosshair);
		zg::slider_int("Flash Alpha", 1, 255, config::get().flashalpha);
		zg::slider_int("Aspect Ratio", 0, 100, config::get().aspect_ratio);
		zg::check_box("Fog", config::get().fog);
		if (config::get().fog) {
			zg::colorpicker("fog clr", config::get().fog_color);
			zg::slider_int("Fog Distance", 0, 2500, config::get().fog_distance);
			zg::slider_int("Fog Density", 0, 100, config::get().fog_density);
		}
		zg::check_box("Trails", config::get().trails);
		if (config::get().trails) {
			zg::colorpicker("trtailsclr1", config::get().trails_clr1, 22);
			zg::colorpicker("trtailsclr2", config::get().trails_clr2);
		}
		zg::check_box("OOF Arrows", config::get().oof_arrows);
		if (config::get().oof_arrows) {
			zg::colorpicker("oofarrowcolro2", config::get().oof_arrows_clr2);
			zg::colorpicker("oofarrowcolro", config::get().oof_arrows_clr, 22);
			zg::slider_int("Arrow Distance", 0, 100, config::get().oof_arrows_dist);
			zg::slider_int("Arrow Size", 0, 30, config::get().oof_arrows_size);
		}
		zg::check_box("Dropped Weapon Box", config::get().dropped_weapon_box);
		if (config::get().dropped_weapon_box) {
			zg::colorpicker("Weaponcboxlr", config::get().dropped_weapon_box_clr);
		}
		zg::check_box("Dropped Weapon Name", config::get().dropped_weapon_name);
		if (config::get().dropped_weapon_name) {
			zg::colorpicker("Weaponcnamelr", config::get().dropped_weapon_name_clr);
		}
		zg::check_box("Dropped Weapon Glow", config::get().dropped_weapon_glow);
		if (config::get().dropped_weapon_glow) {
			zg::colorpicker("Weglowxlr", config::get().dropped_weapon_glow_clr);
		}
		zg::check_box("Radar", config::get().radar);
		zg::combobox("Skybox Changer", skyboxes, config::get().skybox);
		break;
	
	// movement
	case 2:
		zg::begin_group_box(0);
		zg::check_box("Bunny Hop", config::get().bunnyhop);
		zg::check_box("Auto Align", config::get().autoalign);
		zg::check_box("Head Bounce", config::get().headbounce);
		if (config::get().headbounce) {
			zg::keybind("headbouncekey", config::get().headbounce_key, config::get().headbounce_key_s);
		}
		zg::check_box("Pixel Surf", config::get().pixelsurf);	
		if (config::get().pixelsurf) {
			zg::keybind("pskey", config::get().pixelsurf_key, config::get().pixelsurf_key_s);
			zg::slider_int("Pixel Surf Prediction Ticks", 1, 12, config::get().ps_ticks);
		}
		zg::check_box("Jumpbug", config::get().jumpbug);
		if (config::get().jumpbug) {
			zg::keybind("jbkey", config::get().jumpbug_key, config::get().jumpbug_key_s);
		}
		zg::check_box("Edgebug", config::get().edgebug);
		if (config::get().edgebug) {
			zg::keybind("ebkey", config::get().edgebug_key, config::get().edgebug_key_s);
			zg::slider_int("Edgebug Prediction Ticks", 0, 256, config::get().eb_ticks);
			zg::slider_int("Edgebug Lock Amount", 0, 100, config::get().eb_lock_speed);
			zg::check_box("Edgebug Detection", config::get().edgebugdetection);
			zg::check_box("Edgebug Effect", config::get().edgebugeffect);
		}
		zg::check_box("LJ Bind", config::get().ljbind);
		if (config::get().ljbind) {
			zg::keybind("ljbindkey", config::get().ljbind_key, config::get().ljbind_key_s);
		}
		zg::check_box("Edge Jump", config::get().edgejump);
	        if (config::get().edgejump) {
			zg::keybind("ejkey", config::get().edgejump_key, config::get().edgejump_key_s);
		}
		zg::check_box("Mini Jump", config::get().minijump);
		if (config::get().minijump) {
			zg::keybind("Mini Jumpkey", config::get().minijump_key, config::get().minijump_key_s);
		}
		zg::check_box("Ladder Jump", config::get().ladderjump);
		if (config::get().ladderjump) {
			zg::keybind("lajkey", config::get().ladderjump_key, config::get().ladderjump_key_s);
		}
		zg::check_box("Ladder Glide", config::get().ladder_glide);
		if (config::get().ladder_glide) {
			zg::check_box("Ladder Glide Lock", config::get().ladder_glide_lock);
			zg::keybind("lagkey", config::get().ladder_glide_key, config::get().ladder_glide_key_s);
		}
		zg::check_box("Fast Duck", config::get().fastduck);

		zg::begin_group_box(1);
			zg::check_box("Velocity Indicator", config::get().velocityind);
		if (config::get().velocityind) {
			zg::check_box("Dynamic Colors", config::get().dynamic_velo);
			if (config::get().dynamic_velo) {
				zg::colorpicker("minus", config::get().minus_velo_clr, 66);
				zg::colorpicker("even", config::get().even_velo_clr, 44);
				zg::colorpicker("plus", config::get().plus_velo_clr, 22);
				zg::colorpicker("ultra", config::get().ultra_velo_clr);
			zg::check_box("Rainbow Velocity", config::get().rainbow_velocity);
		}
		else {
			zg::colorpicker("velo", config::get().velo_clr);
		}
			zg::combobox("Indicator Style", indstyle, config::get().ind_style);
			zg::slider_int("Velocity Indicator Position", 0, 2000, config::get().velocityind_offset);
			zg::check_box("Alpha Velocity", config::get().alpha_velocity);
			if (config::get().alpha_velocity) {
				zg::slider_int("Alpha Velocity Cutoff", 0, 255, config::get().alpha_velocity_cutoff);
			}
		}
		zg::check_box("Stamina Indicator", config::get().staminaind);
		if (config::get().staminaind) {
			zg::colorpicker("staminaclr", config::get().stamina_clr);
			zg::check_box("Alpha Stamina", config::get().alpha_stamina);
			zg::slider_int("Stamina Indicator Position", 0, 2000, config::get().staminaind_offset);
		}
		zg::check_box("Movement Indicators", config::get().indicators);
		if (config::get().indicators) {
			zg::colorpicker_noA("indicators_clr", config::get().indicators_clr);
			zg::check_box("Caps", config::get().indicators_caps);
			zg::slider_int("Movement Indicator Position", 0, 2000, config::get().indicators_offset);
		}
		zg::check_box("Velocity Graph", config::get().velocitygraph);
		if (config::get().velocitygraph) {
			zg::colorpicker("vgraphclr", config::get().velocity_graph_clr);
		}
		zg::check_box("Stamina Graph", config::get().staminagraph);
		if (config::get().staminagraph) {
			zg::colorpicker("sgraphclr", config::get().stamina_graph_clr);
		}
		zg::slider_int("Graph Width", 0, 2000, config::get().graph_w);
		zg::slider_int("Graph Offset", 0, 2000, config::get().graph_y);
		

		break;

	// misc
	case 3:
		/*1*/
		zg::begin_group_box(0);

		zg::check_box("Watermark", config::get().watermark);
		if (config::get().watermark) {
			zg::textinput("", config::get().watermark_format, 40);
		}
		zg::check_box("Interwebz Watermark", config::get().watermark_alt);
		if(config::get().watermark_alt) {
			zg::combobox("Watermark Text", watermark_alt_type, config::get().watermark_alt_type);
		}
		zg::check_box("Spectator List", config::get().spectatorlist);
		if (config::get().spectatorlist) {
			zg::colorpicker("spec_text_clr", config::get().spectatorlist_text_clr, 88);
			zg::colorpicker("spec_gradient_bottom_clr", config::get().spectatorlist_gradient_bottom_clr, 44);
			zg::colorpicker("spec_gradient_top_clr", config::get().spectatorlist_gradient_top_clr, 66);
			zg::colorpicker("spec_nospec_clr", config::get().spectatorlist_nospec_clr, 22);
			zg::colorpicker("spec_yesspec_clr", config::get().spectatorlist_yesspec_clr);
			zg::combobox("Spectator List Style", { "Clarity", "Interwebz" }, config::get().spectatorlist_style);
			zg::combobox("Spectator Capitalization",speccapitalization, config::get().speccapitalization);
		} 
		zg::check_box("Disable Panorama Blur", config::get().disablepanoramablur);
		zg::check_box("Auto Accept", config::get().autoaccept);
		zg::check_box("Jumpstats", config::get().jumpstats);
		zg::check_box("Spotify Now Playing", config::get().spotify);
		zg::check_box("Keystrokes", config::get().keystrokes);
		if (config::get().keystrokes) {
			zg::colorpicker("keystrokes_p_clr", config::get().keystrokes_p_clr);
			zg::colorpicker("keystrokes_clr", config::get().keystrokes_clr, 22);
			zg::check_box("Jump and Crouch", config::get().keystrokes_cj);
			zg::slider_int("Keystrokes Position", 0, 2000, config::get().keystrokes_offset);
		}
		zg::check_box("Hit Info", config::get().hit_info);
		zg::check_box("Hit Marker", config::get().hit_marker);
		if (config::get().hit_marker) {
			zg::colorpicker("hit_marker_clr", config::get().hit_marker_clr);
		}
		zg::check_box("Hit Sound", config::get().hit_sound);
		if (config::get().hit_sound) {	
			zg::combobox("Hit Sound Style", hitsoundstyle, config::get().hit_sound_style);
		}	
		zg::check_box("Checkpoints", config::get().checkpoint);
		// need to do checkboxes for keybinds?????
		if (config::get().checkpoint) {
			zg::check_box("Checkpoint Key", config::get().checkpoint_1);
			zg::keybind("Checkpoint Key", config::get().checkpoint_key, config::get().checkpoint_key_s);
			zg::check_box("Teleport Key", config::get().checkpoint_2);
			zg::keybind("Teleport Key", config::get().teleport_key, config::get().teleport_key_s);
			zg::check_box("Next Checkpoint Key", config::get().checkpoint_3);
			zg::keybind("Next Checkpoint Key", config::get().teleport_nextkey, config::get().teleport_nextkey_s);
			zg::check_box("Previous Checkpoint Key", config::get().checkpoint_4);
			zg::keybind("Previous Checkpoint Key", config::get().teleport_prevkey, config::get().teleport_prevkey_s);
			zg::check_box("Undo Checkpoint Key", config::get().checkpoint_5);
			zg::keybind("Undo Checkpoint Key", config::get().teleport_undokey, config::get().teleport_undokey_s);
		//zg::check_box("Grenade Prediction", config::get().nadepred);
		//zg::check_box("Rank Revealer", config::get().rankreveal);
		//zg::check_box("Blockbot", config::get().blockbot);
		//zg::keybind("blockbotkey", config::get().blockbot_key, config::get().blockbot_key_s);
		//zg::check_box("Vote Revealer", config::get().vote_revealer);
		}

		/*2*/
		zg::begin_group_box(1);
		if (zg::button("Connect To Saturn.pro"))
			interfaces::engine->execute_cmd("connect 209.142.103.1:27075");
		if (zg::button("Connect To Moi's Movement"))
			interfaces::engine->execute_cmd("connect 192.223.24.157:27015");

		zg::combobox( "Clantag", { "Off", "Odio", "Yodie gang" }, config::get().clantag );
		zg::check_box("Discord RPC", config::get().discordrpc); //Uncomment this once it does something.
		zg::check_box("Motion Blur", config::get().mb_enable);
		if (config::get().mb_enable) {
			zg::check_box("Forward Enable", config::get().mb_fw_enable);
			zg::slider_int("Falling Min", 0, 50, config::get().mb_fallingMin);
			zg::slider_int("Falling Max", 0, 50, config::get().mb_fallingMax);
			zg::slider_int("Falling Intensity", 0, 8, config::get().mb_fallingIntensity);
			zg::slider_int("Rotation Intensity", 0, 8, config::get().mb_rotationIntensity);
			zg::slider_int("Strength", 0, 8, config::get().mb_strength);

		}
		break;

	// config
	case 4:
		/*1*/
		zg::begin_group_box(0);
		if (zg::button("Uninject", true)) {
			menu::uninject = true;
		}

		zg::textinput("Config Name", config::get().new_config_name);
		zg::combobox("Configs", manager::get().files.size() <= 0 ? hah : manager::get().files, config::get().selected_config);
		if (zg::button("Open Config Folder", false)) {
			ShellExecute(0, 0, "explorer.exe", manager::get().configs_path.c_str(), 0, SW_SHOW);
		}

		if (zg::button("Create Config", true)) {
			if (config::get().new_config_name.find(".json") == -1)
				config::get().new_config_name += ".json";

			manager::get().save(config::get().new_config_name.c_str());
			manager::get().config_files();

			config::get().new_config_name = "";

			config::get().selected_config = manager::get().files.size() - 1;
		}

		if (zg::button("Save Config", true)) {
			if (!manager::get().files.size())
				return;

			manager::get().save(manager::get().files[config::get().selected_config]);
			manager::get().config_files();
		}
		if (zg::button("Load Config", false)) {
			if (!manager::get().files.size())
				return;
			manager::get().load(manager::get().files[config::get().selected_config]);
			menu::reloadfonts = true;
			srender::initialize();
			force_update();
		}

		/*if (zg::button("Remove", true)) {
			/*if (vConfig.size() > 0) {
				C::Remove(vConfig.at(iConfigSelection));
				C::Refresh();
			}
		}*/

		if (zg::button("Refresh")) {
			manager::get().config_files();
		}
		zg::textinput("Indicator Font", config::get().indicator_font, 100);
		zg::slider_int("Indicator Size", 1, 75, config::get().indicator_size);
		zg::textinput("Esp Font", config::get().esp_font, 100);
		zg::slider_int("Esp Size", 1, 75, config::get().esp_font_size);
		zg::combobox("Font Flags", font_flags, config::get().font_flags);
		if (zg::button("Reload Fonts")) {
		menu::reloadfonts = true;
		srender::initialize();
		}

		/*2*/
		zg::begin_group_box(1);
		zg::check_box("Knife Changer", config::get().knifechanger);
		if (config::get().knifechanger) {
			zg::combobox("Knife Model",knifetypes, config::get().knife);
			zg::numberinput("Skin ID", config::get().knife_skin, 4);
			zg::numberinput("Seed", config::get().knife_seed, 4);
		if (zg::button("Update", false))
			force_update();
		}
		// main color
		zg::text("Main Color");
		zg::colorpicker_noA("Main Color", config::get().main_clr);

		break;
	}

	if (savedtab != menu::current_tab)
	{
		zg::prevctrl = zg::NONE;
		zg::disable_elements = false;
		savedtab = menu::current_tab;
	}

	/*focusing elements like keybind, multi combo, color picker, combo, etc*/
	zg::focus_elements();

	/*menu movement*/
	int menu_movement_y = variables::menu::y - title_height; // makes y an lvalue so it can be passed to menu_movement
	zg::menu_movement(variables::menu::x, menu_movement_y, variables::menu::w, tabs_height + title_height);
	variables::menu::y = menu_movement_y + title_height;

	/*reset blocking*/
	zg::disable_elements = false;
}
