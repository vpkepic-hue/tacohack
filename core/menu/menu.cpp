#include "menu.hpp"
#include "../config/config.h"
#include "../hooks/hooks.hpp"
std::vector<std::string> hah = { "None" };
std::vector<std::string> healthstyle = { "Bar", "Text Only" };
std::vector<std::string> indstyle = { {"Only Speed"}, {"Show Pre for Time"}, {"Always Show Pre"} };
//std::vector < std::string> knifetypes = { {"T Knife"}, {"CT Knife" }, {"Bayonet"},{"M9 Bayonet"},{"Karambit"} ,{"Bowie"} ,{"Butterfly"} ,{"Falchion Knife"} ,{"Flip Knife"} ,{"Gut Knife"} ,{"Huntsman Knife"} ,{"Shadow Daggers"} ,{"Navaja Knife"} ,{"Stiletto"}, {"Talon Knife"} , {"Ursus"} , {"Canis"}, {"Outdoor"}, {"Cord"}, {"Skeleton Knife"}, {"Classic"} };
std::vector<std::string> hitsoundstyle = { "Area Switch Press", "Money Collect", "Beep"};
std::vector < std::string> knifetypes = { "Default","Bayonet","M9 Bayonet","Karambit","Bowie","Butterfly","Falchion","Flip","Gut","Huntsman","Shaddow-Daggers","Navaja","Stiletto","Talon","Ursus"};
std::vector<std::string> hitboxes = {"Head", "Neck", "Chest", "Pelvis", };
std::vector<std::string> weapons = { "Pistol", "Heavy Pistol", "Shotgun", "Heavy", "SMG" , "Rifle" , "Sniper" , "Auto Sniper" };
std::vector<std::string>skyboxes={"None","Tibet","Baggage","Italy","Aztec","Vertigo","Daylight","Daylight2","Clouds","Clouds2","Gray","Clear","Canals","Cobblestone","Assault","Cloudsdark","Night","Night2","Nightflat","Dusty","Rainy"};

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
	/*static auto fn = reinterpret_cast<std::int32_t(__thiscall*)(void*, std::int32_t)>(utilities::pattern_scan("client.dll", "55 8B EC 51 53 56 8B 75 08 8B D9 57 6B FE 34"));

	auto element = find_hud_element<std::uintptr_t*>(("CCSGO_HudWeaponSelection"));

	auto hud_weapons = reinterpret_cast<hud_weapons_t*>(std::uintptr_t(element) - 0xA0);
	if (hud_weapons == nullptr)
		return;

	if (!*hud_weapons->get_weapon_count())
		return;

	for (std::int32_t i = 0; i < *hud_weapons->get_weapon_count(); i++)
		i = fn(hud_weapons, i);*/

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

	/*drawing menu*/
	draw_list->rect_fill_init(variables::menu::x, variables::menu::y, variables::menu::w, variables::menu::h, color(20, 20, 20, zg::alpha));
	draw_list->rect_init(variables::menu::x + 1, variables::menu::y + 1, variables::menu::w - 2, 45, color(50, 50, 50, zg::alpha));
	draw_list->rect_init(variables::menu::x + 1, variables::menu::y + 1, variables::menu::w - 2, variables::menu::h - 2, color(50, 50, 50, zg::alpha));

	/*buttons for tabs*/
	if (zg::tabbutton(variables::menu::x + 4, variables::menu::y + 4, 130, 39, "Aimbot", 0))
		current_tab = 0;
	if (zg::tabbutton(variables::menu::x + 130 + 4 + 2, variables::menu::y + 4, 130, 39, "Visuals", 1))
		current_tab = 1;
	if (zg::tabbutton(variables::menu::x + 260 + 4 + 4, variables::menu::y + 4, 130, 39, "Misc", 2))
		current_tab = 2;
	if (zg::tabbutton(variables::menu::x + 390 + 4 + 6, variables::menu::y + 4, 130, 39, "Config", 3))
		current_tab = 3;

	switch (current_tab)
	{
	case 0:
		/*1*/
		zg::begin_group_box(0);
		zg::check_box("Aimbot", config::get().aimbot);
		zg::keybind("aimbot_key", config::get().aimbot_key, config::get().aimbot_key_s);
		zg::combobox("Weapon", weapons, weapon_selection);
		switch (weapon_selection)
		{
		case 0:
			zg::combobox("Hitbox", hitboxes, config::get().pistol_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().pistol_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().pistol_smoothing);
			zg::check_box("Autowall", config::get().pistol_autowall);
			zg::slider_int("Autowall Min Dmg", 1, 100, config::get().pistol_autowall_dmg);
			break;
		case 1:
			zg::combobox("Hitbox", hitboxes, config::get().heavy_pistol_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().heavy_pistol_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().heavy_pistol_smoothing);
			zg::check_box("Autowall", config::get().heavy_pistol_autowall);
			zg::slider_int("Autowall Min Dmg", 1, 100, config::get().heavy_pistol_autowall_dmg);
			break;
		case 2:
			zg::combobox("Hitbox", hitboxes, config::get().shotgun_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().shotgun_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().shotgun_smoothing);
			zg::check_box("Autowall", config::get().shotgun_autowall);
			zg::slider_int("Autowall Min Dmg", 1, 100, config::get().shotgun_autowall_dmg);
			break;
		case 3:
			zg::combobox("Hitbox", hitboxes, config::get().heavy_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().heavy_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().heavy_smoothing);
			zg::check_box("Autowall", config::get().heavy_autowall);
			zg::slider_int("Autowall Min Dmg", 1, 100, config::get().heavy_autowall_dmg);
			break;
		case 4:
			zg::combobox("Hitbox", hitboxes, config::get().smg_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().smg_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().smg_smoothing);
			zg::check_box("Autowall", config::get().smg_autowall);
			zg::slider_int("Autowall Min Dmg", 1, 100, config::get().smg_autowall_dmg);
			break;
		case 5:
			zg::combobox("Hitbox", hitboxes, config::get().rifle_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().rifle_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().rifle_smoothing);
			zg::check_box("Autowall", config::get().rifle_autowall);
			zg::slider_int("Autowall Min Dmg", 1, 100, config::get().rifle_autowall_dmg);
			break;
		case 6:
			zg::combobox("Hitbox", hitboxes, config::get().sniper_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().sniper_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().sniper_smoothing);
			zg::check_box("Autowall", config::get().sniper_autowall);
			zg::slider_int("Autowall Min Dmg", 1, 100, config::get().sniper_autowall_dmg);
			break;
		case 7:
			zg::combobox("Hitbox", hitboxes, config::get().autosniper_hitbox);
			zg::slider_int("Aim FOV", 0, 180, config::get().autosniper_aimbot_fov);
			zg::slider_int("Aim Smoothing", 0, 100, config::get().autosniper_smoothing);
			zg::check_box("Autowall", config::get().autosniper_autowall);
			zg::slider_int("Autowall Min Dmg", 1, 100, config::get().autosniper_autowall_dmg);
			break;
		}
		/*2*/
		zg::begin_group_box(1);
		//zg::check_box("RCS", config::get().rcs);
		zg::check_box("Silent Aim", config::get().aimbot_silent);
		zg::check_box("Non Sticky", config::get().non_sticky_aimbot);
		zg::check_box("Backtrack", config::get().backtrack);
		zg::slider_int("Backtrack Time", 1, 12, config::get().backtrack_time);
		break;
	case 1:
		/*1*/
		zg::begin_group_box(0);
		zg::check_box("Name Esp", config::get().nameesp);
		zg::colorpicker("nameespclr", config::get().nameesp_clr);
		zg::check_box("Box Esp", config::get().boxesp);
		zg::colorpicker("boxespclr", config::get().boxesp_clr);
		zg::check_box("Health Esp", config::get().healthesp);
		zg::combobox("Health Esp Style", healthstyle, config::get().healthesp_s);
		zg::check_box("Weapon Esp", config::get().weaponesp);
		zg::check_box("Bone Esp", config::get().boneesp);
		zg::check_box("Glow", config::get().glow);
		zg::colorpicker("glowclr", config::get().glow_visible_clr);
		zg::check_box("Invisible Glow", config::get().invisibleglow);
		zg::colorpicker("invisglowclr", config::get().glow_invisible_clr);
		zg::check_box("Visible Chams", config::get().visible_chams);
		zg::colorpicker("visiblechamsclr", config::get().visible_chams_clr);
		zg::check_box("Invisible Chams", config::get().invisible_chams);
		zg::colorpicker("invisiblechamsclr", config::get().invisible_chams_clr);
		zg::check_box("Backtrack Chams", config::get().backtrack_chams);
		zg::colorpicker("backtrackcahmsclr1", config::get().backtrack_chams_clr2);
		zg::colorpicker("backtrackcahmsclr2", config::get().backtrack_chams_clr1, 22);


		zg::begin_group_box(1);
		zg::slider_int("Flash Alpha", 1, 255, config::get().flashalpha);
		zg::check_box("Wireframe Smoke", config::get().nosmoke);
		zg::check_box("Fog", config::get().fog);
		zg::colorpicker("fog clr", config::get().fog_color);
		zg::slider_int("Fog Distance", 0, 2500, config::get().fog_distance);
		zg::slider_int("Fog Density", 0, 100, config::get().fog_density);
		zg::check_box("Trails", config::get().trails);
		zg::colorpicker("trtailsclr1", config::get().trails_clr1, 22);
		zg::colorpicker("trtailsclr2", config::get().trails_clr2);
		zg::check_box("OOF Arrows", config::get().oof_arrows);
		zg::colorpicker("oofarrowcolro2", config::get().oof_arrows_clr2);
		zg::colorpicker("oofarrowcolro", config::get().oof_arrows_clr, 22);
		zg::slider_int("Arrow Distance", 0, 100, config::get().oof_arrows_dist);
		zg::slider_int("Arrow Size", 0, 30, config::get().oof_arrows_size);
		zg::check_box("Force Crosshair", config::get().force_crosshair);
		zg::check_box("Dropped Weapon Box", config::get().dropped_weapon_box);
		zg::colorpicker("Weaponcboxlr", config::get().dropped_weapon_box_clr);
		zg::check_box("Dropped Weapon Name", config::get().dropped_weapon_name);
		zg::colorpicker("Weaponcnamelr", config::get().dropped_weapon_name_clr);
		zg::check_box("Dropped Weapon Glow", config::get().dropped_weapon_glow);
		zg::colorpicker("Weglowxlr", config::get().dropped_weapon_glow_clr);
		zg::check_box("Radar", config::get().radar);
		zg::combobox("Skybox Changer", skyboxes, config::get().skybox);
		zg::slider_int("Aspect Ratio", 0, 100, config::get().aspect_ratio);
		//zg::check_box("Fps Boost", config::get().fps_boost);
		//zg::check_box("Custom Hud", config::get().custom_hud);
		break;
	case 2:
		/*1*/
		zg::begin_group_box(0);
		zg::check_box("Bunny Hop", config::get().bunnyhop);
		zg::check_box("Jumpbug", config::get().jumpbug);
		zg::keybind("jbkey", config::get().jumpbug_key, config::get().jumpbug_key_s);
		zg::check_box("Edgebug", config::get().edgebug);
		zg::keybind("ebkey", config::get().edgebug_key, config::get().edgebug_key_s);
		zg::slider_int("Edgebug Lock Amount", 0, 100, config::get().eb_lock_speed);
		zg::check_box("Edge Jump", config::get().edgejump);
		zg::keybind("ejkey", config::get().edgejump_key, config::get().edgejump_key_s);
		zg::check_box("LJ Bind", config::get().ljbind);
		zg::keybind("ljbindkey", config::get().ljbind_key, config::get().ljbind_key_s);
		zg::check_box("Mini Jump", config::get().minijump);
		zg::keybind("Mini Jumpkey", config::get().minijump_key, config::get().minijump_key_s);
		zg::check_box("Fast Duck", config::get().fastduck);
		zg::check_box("Velocity Indicator", config::get().velocityind);
		zg::colorpicker("minus", config::get().minus_velo_clr);
		zg::colorpicker("even", config::get().even_velo_clr, 22);
		zg::colorpicker("plus", config::get().plus_velo_clr, 44);
		zg::slider_int("Velocity Indicator Offset", 0, 2000, config::get().velocityind_offset);
		zg::check_box("Dynamic Velocity Color", config::get().rainbow_velocity);
		zg::check_box("Stamina Indicator", config::get().staminaind);
		zg::colorpicker("staminaclr", config::get().stamina_clr);
		zg::slider_int("Stamina Indicator Offset", 0, 2000, config::get().staminaind_offset);
		zg::combobox("Indicator Style", indstyle, config::get().ind_style);
		zg::check_box("Movement Indicators", config::get().indicators);
		zg::slider_int("Movement Indicator Offset", 0, 2000, config::get().indicators_offset);

		zg::check_box("Velocity Graph", config::get().velocitygraph);
		zg::colorpicker("vgraphclr", config::get().velocity_graph_clr);
		zg::check_box("Stamina Graph", config::get().staminagraph);
		zg::colorpicker("sgraphclr", config::get().stamina_graph_clr);
		zg::slider_int("Graph Width", 0, 2000, config::get().graph_w);
		zg::slider_int("Graph Offset", 0, 2000, config::get().graph_y);

		/*2*/
		zg::begin_group_box(1);
		zg::check_box("Watermark", config::get().watermark);
		zg::check_box("Spectator List", config::get().spectatorlist);
		zg::colorpicker("specclr", config::get().spectatorlist_clr);
		zg::check_box("Edgebug Detection", config::get().edgebugdetection);
		zg::check_box("Edgebug Effect", config::get().edgebugeffect);
		zg::check_box("Disable Panorama Blur", config::get().disablepanoramablur);
		zg::check_box("Auto Accept", config::get().autoaccept);
		zg::check_box("Clantag", config::get().clantag);
		zg::check_box("Jumpstats", config::get().jumpstats);
		zg::check_box("Spotify Now Playing", config::get().spotify);
		zg::check_box("Keystrokes", config::get().keystrokes);
		zg::slider_int("Keystrokes Offset", 0, 2000, config::get().keystrokes_offset);
		zg::check_box("Hit Info", config::get().hit_info);
		zg::check_box("Hit Marker", config::get().hit_marker);
		zg::colorpicker("hit_marker_clr", config::get().hit_marker_clr);
		zg::check_box("Hit Sound", config::get().hit_sound);
		zg::combobox("Hit Sound Style", hitsoundstyle, config::get().hit_sound_style);
		zg::check_box("Grenade Prediction", config::get().nadepred);
		zg::check_box("Rank Revealer", config::get().rankreveal);
		zg::check_box("Blockbot", config::get().blockbot);
		zg::keybind("blockbotkey", config::get().blockbot_key, config::get().blockbot_key_s);
		zg::check_box("Ladder Jump", config::get().ladderjump);
		zg::keybind("lajkey", config::get().ladderjump_key, config::get().ladderjump_key_s);
		zg::check_box("Vote Revealer", config::get().vote_revealer);
		zg::check_box("Ladder Glide", config::get().ladder_glide);
		zg::keybind("lagkey", config::get().ladder_glide_key, config::get().ladder_glide_key_s);
		zg::check_box("Ladder Glide Lock", config::get().ladder_glide_lock);
		zg::check_box("Scaleform HUD", config::get().scaleform_enabled);
		//zg::check_box("Auto Duck", config::get().autoduck);
		//zg::keybind("autoduckkey", config::get().autoduck_key, config::get().autoduck_key_s);
		break;
	case 3:
		/*1*/
		zg::begin_group_box(0);
		if (zg::button("Uninject", true)) {
			menu::uninject = true;
		}

		zg::textinput("Config Name", config::get().new_config_name);
		zg::combobox("Configs", manager::get().files.size() <= 0 ? hah : manager::get().files, config::get().selected_config);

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
		if (zg::button("Reload Fonts")) {
		menu::reloadfonts = true;
		srender::initialize();
		}

		/*2*/
		zg::begin_group_box(1);
		zg::check_box("Knife Changer", config::get().knifechanger);
		zg::combobox("Knife Model",knifetypes, config::get().knife);
		zg::numberinput("Skin ID", config::get().knife_skin, 4);
		zg::numberinput("Seed", config::get().knife_seed, 4);
		if (zg::button("Update", false))
			force_update();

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
	zg::menu_movement(variables::menu::x, variables::menu::y, variables::menu::w, 45);

	/*reset blocking*/
	zg::disable_elements = false;
}
