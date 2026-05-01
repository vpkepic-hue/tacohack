#pragma once
#include <windows.h>
#include <fileapi.h>
#include <ShlObj_core.h>
#include <fstream>
#include <iomanip>
#include "../menu/json.h"
#include "../../dependencies/utilities/singleton.hpp"
#include "../../source-sdk/misc/color.hpp"
#include <filesystem>

using json = nlohmann::json;

class manager : public singleton <manager>
{

	class item {
	public:
		std::string name;
		void* pointer;
		std::string type;

		item(std::string name, void* pointer, std::string type) {
			this->name = name;
			this->pointer = pointer;
			this->type = type;
		}
	};

public:

protected:

	std::vector<item*> items;

public:

	void setup_config();

	void add_item(void* pointer, const char* name, std::string type) {
		items.push_back(new item(std::string(name), pointer, type));
	}

	void setup_item(int* pointer, int value, std::string name) {
		add_item(pointer, name.c_str(), "int");
		*pointer = value;
	}

	void setup_item(bool* pointer, bool value, std::string name) {
		add_item(pointer, name.c_str(), "bool");
		*pointer = value;
	}

	void setup_item(float* pointer, float value, std::string name) {
		add_item(pointer, name.c_str(), "float");
		*pointer = value;
	}

	void setup_item(std::string* pointer, std::string value, std::string name) {
		add_item(pointer, name.c_str(), "string");
		*pointer = value;
	}

	void save(std::string config) {
		std::string folder, file;
		 
		auto get_dir = [&folder, &file, &config]() ->void {
			static TCHAR path[MAX_PATH];
			if (SUCCEEDED(SHGetFolderPath(NULL, CSIDL_APPDATA, NULL, 0, path))) {
				folder = std::string(path) + "\\Odio\\";
				file = std::string(path) + "\\Odio\\" + config;
			}

			CreateDirectory(folder.c_str(), NULL);
		};
		get_dir();

		std::ofstream ofs;

		ofs.open(file + "", std::ios::out | std::ios::trunc);

		json allJson;

		for (auto it : items) {
			json j;

			j["name"] = it->name;
			j["type"] = it->type;

			if (!it->type.compare("int")) {
				j["value"] = (int)*(int*)it->pointer;
			}
			else if (!it->type.compare("float")) {
				j["value"] = (float)*(float*)it->pointer;
			}
			else if (!it->type.compare("bool")) {
				j["value"] = (bool)*(bool*)it->pointer;
			}
			else if (!it->type.compare("string")) {
				j["value"] = (std::string)*(std::string*)it->pointer;
			}

			allJson.push_back(j);
		}

		std::string data = allJson.dump(1);

		ofs << std::setw(4) << data << std::endl;

		ofs.close();
	}

	void load(std::string config) {
		static auto find_item = [](std::vector< item* > items, std::string name) -> item* {
			for (int i = 0; i < (int)items.size(); i++) {
				if (items[i]->name.compare(name) == 0)
					return (items[i]);
			}

			return nullptr;
		};

		static auto right_of_delim = [](std::string const& str, std::string const& delim) -> std::string {
			return str.substr(str.find(delim) + delim.size());
		};

		std::string folder, file;

		auto get_dir = [&folder, &file, &config]() ->void {
			static TCHAR path[MAX_PATH];
			if (SUCCEEDED(SHGetFolderPath(NULL, CSIDL_APPDATA, NULL, 0, path))) {
				folder = std::string(path) + "\\Odio\\";
				file = std::string(path) + "\\Odio\\" + config;
			}

			CreateDirectory(folder.c_str(), NULL);
		};

		get_dir();

		std::ifstream ifs;
		std::string data;

		std::string path = file + "";

		ifs.open(path);

		json allJson;

		ifs >> allJson;

		for (json::iterator it = allJson.begin(); it != allJson.end(); ++it) {
			json j = *it;

			std::string name = j["name"];
			std::string type = j["type"];

			item* m_item = find_item(items, name);

			if (m_item) {
				if (!type.compare("int")) {
					*(int*)m_item->pointer = j["value"].get<int>();
				}
				else if (!type.compare("float")) {
					*(float*)m_item->pointer = j["value"].get<float>();
				}
				else if (!type.compare("bool")) {
					*(bool*)m_item->pointer = j["value"].get<bool>();
				}
				else if (!type.compare("string")) {
					*(std::string*)m_item->pointer = j["value"].get<std::string>();
				}
			}
		}

		ifs.close();
	}

	std::string configs_path;
	std::vector<std::string> files;

	void config_files() {
		std::string folder;

		auto get_dir = [&folder]() -> void {
			static TCHAR path[MAX_PATH];
			if (SUCCEEDED(SHGetFolderPath(NULL, CSIDL_APPDATA, NULL, 0, path))) {
				folder = std::string(path) + "\\Odio\\";
			}

			CreateDirectory(folder.c_str(), NULL);
		};

		get_dir();

		configs_path = folder.c_str();

		files.clear();

		std::string path = folder + "/*.json";// "/*.*";

		WIN32_FIND_DATA fd;

		HANDLE hFind = ::FindFirstFile(path.c_str(), &fd);

		if (hFind != INVALID_HANDLE_VALUE) {
			do {
				if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
					files.push_back(fd.cFileName);
				}
			} while (::FindNextFile(hFind, &fd));

			::FindClose(hFind);
		}
	}
};

class config : public singleton< config >
{
public:
	float main_clr[3];
	
	bool bunnyhop;
	bool discordrpc;
	bool autoalign;

	bool pixelsurf;
	int pixelsurf_key;
	int pixelsurf_key_s;
	int ps_ticks;

	bool headbounce;
	int headbounce_key;
	int headbounce_key_s;

	bool velocityind;
	bool dynamic_velo;
	int velocityind_offset;
	bool alpha_velocity;
	int alpha_velocity_cutoff;

	bool staminaind;
	int staminaind_offset;
	bool alpha_stamina;

	int ind_style;

	bool jumpbug;
	int jumpbug_key;
	int jumpbug_key_s;

	bool edgebug;
	bool lock_mouse_on_eb;
	int edgebug_key;
	int edgebug_key_s;
	int eb_ticks;
	int eb_lock_speed;

	bool edgejump;
	int edgejump_key;
	int edgejump_key_s;
	bool untoggle_on_lj;

	int flashalpha;

	bool glow;
	bool invisibleglow;
	float glow_visible_clr[4];
	float glow_invisible_clr[4];

	bool nosmoke;

	bool skyremoval;
	bool postprocessremoval;
	bool bloomremoval;
	bool shadowremoval;
	bool swayscaleremoval;

	bool disablepanoramablur;

	bool velocitygraph;
	bool staminagraph;
	int graph_w;
	int graph_y;
	float velocity_graph_clr[4];
	float stamina_graph_clr[4];

	bool boxesp;
	float boxesp_clr[4];
	int esp_style;
	int esp_corner_size;

	bool nameesp;
	float nameesp_clr[4];

	bool healthesp;
	int healthesp_s;

	bool weaponesp;
	
	bool spectatorlist;
	int speccapitalization;
	int spectatorlist_style;
	int spectatorlist_x;
	int spectatorlist_y;
	int spectatorlist_w;
	int spectatorlist_h;
	float spectatorlist_text_clr[4];
	float spectatorlist_gradient_bottom_clr[4];
	float spectatorlist_gradient_top_clr[4];
	float spectatorlist_nospec_clr[4];
	float spectatorlist_yesspec_clr[4];

	bool edgebugdetection;
	bool edgebugeffect;

	bool ljbind;
	int ljbind_key;
	int ljbind_key_s;

	bool aimbot;
	int aimbot_key;
	int aimbot_key_s;
	bool aimbot_silent;
	bool rcs;


	bool autoaccept;

	int clantag;

	bool clantag2;
	
	bool namespam;

	bool fog;
	int fog_distance;
	int fog_density;
	float fog_color[4];

	int indicator_size;

	bool jumpstats;

	bool backtrack;
	int backtrack_time;
	bool backtrack_chams;
	float backtrack_chams_clr1[4];
	float backtrack_chams_clr2[4];
	int backtrack_chams_material;
	std::string backtrack_chams_custom;

	bool watermark;
	std::string watermark_format;
	bool watermark_alt;
	int watermark_alt_type;
	int watermark_alt_x;
	int watermark_alt_y;
	int watermark_alt_w;
	int watermark_alt_h;
	bool fastduck;

	bool trails;
	float trails_clr1[4];
	float trails_clr2[4];

	bool oof_arrows;
	int oof_arrows_size;
	int oof_arrows_dist;
	float oof_arrows_clr[4];
	float oof_arrows_clr2[4];

	bool visible_chams;
	float visible_chams_clr[4];
	bool invisible_chams;
	float invisible_chams_clr[4];

	bool spotify;
	bool rainbow_velocity;

	bool force_crosshair;
	
	bool boneesp;

	bool keystrokes;
	int keystrokes_offset;
	bool keystrokes_cj;
	float keystrokes_clr[4];
	float keystrokes_p_clr[4];

	bool minijump;
	int minijump_key;
	int minijump_key_s;

	bool hit_info;
	bool hit_sound;
	int hit_sound_style;
	bool hit_marker;
	float hit_marker_clr[4];

	bool knifechanger;
	int knife;
	int knife_skin;
	int knife_seed;

	bool indicators;
	float indicators_clr[3];
	bool indicators_caps;
	int indicators_offset;

	bool non_sticky_aimbot;
	
	bool dropped_weapon_box;
	float dropped_weapon_box_clr[4];
	bool dropped_weapon_name;
	float dropped_weapon_name_clr[4];
	bool dropped_weapon_glow;
	float dropped_weapon_glow_clr[4];

	bool fps_boost;

	bool nadepred;

	bool custom_hud;

	bool pistol_autowall;
	int pistol_autowall_dmg;
	int pistol_aimbot_fov;
	int pistol_hitbox;
	int pistol_smoothing;

	bool heavy_pistol_autowall;
	int heavy_pistol_autowall_dmg;
	int heavy_pistol_aimbot_fov;
	int heavy_pistol_hitbox;
	int heavy_pistol_smoothing;

	bool shotgun_autowall;
	int shotgun_autowall_dmg;
	int shotgun_aimbot_fov;
	int shotgun_hitbox;
	int shotgun_smoothing;

	bool heavy_autowall;
	int heavy_autowall_dmg;
	int heavy_aimbot_fov;
	int heavy_hitbox;
	int heavy_smoothing;

	bool smg_autowall;
	int smg_autowall_dmg;
	int smg_aimbot_fov;
	int smg_hitbox;
	int smg_smoothing;

	bool rifle_autowall;
	int rifle_autowall_dmg;
	int rifle_aimbot_fov;
	int rifle_hitbox;
	int rifle_smoothing;

	bool sniper_autowall;
	int sniper_autowall_dmg;
	int sniper_aimbot_fov;
	int sniper_hitbox;
	int sniper_smoothing;

	bool autosniper_autowall;
	int autosniper_autowall_dmg;
	int autosniper_aimbot_fov;
	int autosniper_hitbox;
	int autosniper_smoothing;

	bool radar;
	bool rankreveal;

	bool blockbot;
	int blockbot_key;
	int blockbot_key_s;
	int skybox;

	bool ladderjump;
	int ladderjump_key;
	int ladderjump_key_s;

	bool vote_revealer;

	bool autoduck;
	int autoduck_key;
	int autoduck_key_s;

	int aspect_ratio;
	std::string indicator_font;
	std::string esp_font;
	int esp_font_size;

	float velo_clr[4];
	float ultra_velo_clr[4];
	float plus_velo_clr[4];
	float even_velo_clr[4];
	float minus_velo_clr[4];
	float stamina_clr[4];

	bool ladder_glide;
	int ladder_glide_key;
	int ladder_glide_key_s;
	bool ladder_glide_lock;

	int font_flags;

	bool mb_enable;
	bool mb_fw_enable;
	int mb_fallingMin;
	int mb_fallingMax;
	int mb_fallingIntensity;
	int mb_rotationIntensity;
	int mb_strength;

	bool checkpoint;
	bool checkpoint_1;
	bool checkpoint_2;
	bool checkpoint_3;
	bool checkpoint_4;
	bool checkpoint_5;
	int checkpoint_key;
	int checkpoint_key_s;
	int teleport_key;
	int teleport_key_s;
	int teleport_nextkey;
	int teleport_nextkey_s;
	int teleport_prevkey;
	int teleport_prevkey_s;
	int teleport_undokey;
	int teleport_undokey_s;

	int selected_config = 0;
	std::string new_config_name;
};
