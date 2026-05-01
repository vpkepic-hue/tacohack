#include "../../dependencies/utilities/csgo.hpp"
#include "../features/features.hpp"
#include "../features/cheats/engine_prediction.hpp"
#include "../features/cheats/scaleform.hpp"
#include "../menu/menu.hpp"
#include "../config/config.h"
#include "../features/cheats/events.hpp"
#include "../features/cheats/skins/parser.hpp"
#include "../features/cheats/skins/skinchanger.hpp"
#include "../../dependencies/interfaces/animstate.h"
#include <intrin.h>
#include <TlHelp32.h>
#include <numbers>

hooks::create_move::fn create_move_original = nullptr;
hooks::paint_traverse::fn paint_traverse_original = nullptr;
hooks::frame_stage_notify::fn frame_stage_notify_original = nullptr;
hooks::reset::fn reset_original = nullptr;
hooks::present::fn present_original = nullptr;
hooks::draw_model_execute::fn draw_model_execute_original = nullptr;
hooks::lock_cursor::fn lock_cursor_original = nullptr;
hooks::emit_sound::fn emit_sound_original = nullptr;
hooks::do_post_screen_effects::fn do_post_screen_effects_original = nullptr;
hooks::overidemouseinput::fn overidemouseinput_original = nullptr;
hooks::on_screen_size_changed::fn on_screen_size_changed_original = nullptr;
hooks::draw_print_text::fn draw_print_text_original = nullptr;
hooks::hkCheckFileCRCsWithServer::fn hkCheckFileCRCsWithServer_original = nullptr;
hooks::modify_eye_position::fn modify_eye_position_original = nullptr;
hooks::level_init_pre_entity::fn level_init_pre_entity_original = nullptr;
hooks::level_shutdown::fn level_shutdown_original = nullptr;
hooks::set_image_data_r8g8b8a8::fn set_image_data_r8g8b8a8_original = nullptr;

bool hooks::initialize() {
	const auto paint_traverse_target = reinterpret_cast<void*>(get_virtual(interfaces::panel, 41));
	const auto frame_stage_notify = reinterpret_cast<void*>(get_virtual(interfaces::client, 37));
	const auto reset_target = reinterpret_cast<void*>(get_virtual(interfaces::directx, 16));
	const auto present_target = reinterpret_cast<void*>(get_virtual(interfaces::directx, 17));
	const auto emit_sound = reinterpret_cast<void*>(get_virtual(interfaces::engine_sound, 5));
	const auto lock_cursor_target = reinterpret_cast<void*>(get_virtual(interfaces::surface, 67));
	const auto do_post_screen_effects_target = reinterpret_cast<void*>(get_virtual(interfaces::clientmode, 44));
	const auto draw_model_execute = reinterpret_cast<void*>(get_virtual(interfaces::model_render, 21));
	const auto overidemouseinput_target = reinterpret_cast<void*>(get_virtual(interfaces::clientmode, 23));
	const auto create_move_target = reinterpret_cast<void*>(get_virtual(interfaces::clientmode, 24));
	const auto on_screen_size_changed_target = reinterpret_cast<void*>(get_virtual(interfaces::surface, 116));
	auto draw_print_text_target = reinterpret_cast<void*>(get_virtual(interfaces::surface, 28));
	
	// CheckFileCRCs - DISABLED (causes team selection issues)
	void* hkCheckFileCRCsWithServer_target = nullptr;
	
	// Scaleform hooks - for Panorama UI modifications
	void* level_init_pre_entity_target = nullptr;
	void* level_shutdown_target = nullptr;
	void* set_image_data_r8g8b8a8_target = nullptr;
	
	// Try to find Scaleform hook signatures (non-critical, can fail)
	// Using pattern_scan_silent to avoid error popups for optional hooks
	try {
		// level_init_pre_entity - called when a map loads
		// This signature may be outdated - if it fails, Scaleform just won't work
		auto result = utilities::pattern_scan_silent("client.dll", "55 8B EC 51 53 56 57 8B F9 8B 0D ? ? ? ? 8B 01 8B 50 44");
		if (result) {
			level_init_pre_entity_target = reinterpret_cast<void*>(result);
		}
	}
	catch (...) {
		level_init_pre_entity_target = nullptr;
	}

	try {
		// level_shutdown - called when a map unloads
		auto result = utilities::pattern_scan_silent("client.dll", "55 8B EC 51 56 8B 35 ? ? ? ? 57 8B F9 8B CE 8B 06");
		if (result) {
			level_shutdown_target = reinterpret_cast<void*>(result);
		}
	}
	catch (...) {
		level_shutdown_target = nullptr;
	}

	try {
		// set_image_data_r8g8b8a8 - for custom weapon icons in Panorama
		auto result = utilities::pattern_scan_silent("panorama.dll", "55 8B EC 83 EC 10 53 56 57 8B 7D 14");
		if (result) {
			set_image_data_r8g8b8a8_target = reinterpret_cast<void*>(result);
		}
	}
	catch (...) {
		set_image_data_r8g8b8a8_target = nullptr;
	}
	
	// Try to find modify_eye_position signature (non-critical, can fail)
	void* modify_eye_position_target = nullptr;
	try {
		auto result = utilities::pattern_scan("client.dll", "55 8B EC 83 E4 F8 83 EC 70 56 57 8B F9 89 7C 24 14 83 7F 60");
		if (result) {
			modify_eye_position_target = reinterpret_cast<void*>(result);
		}
	}
	catch (...) {
		// Signature not found, will skip this hook
		modify_eye_position_target = nullptr;
	}

	window = FindWindowW(L"Valve001", NULL);
	m_wndproc = reinterpret_cast<WNDPROC>(SetWindowLongW(window, GWL_WNDPROC, reinterpret_cast<LONG>(wndproc)));


	if (MH_Initialize() != MH_OK)
		throw std::runtime_error("failed to initialize MH_Initialize.");

	if (MH_CreateHook(reset_target, &reset::hook, reinterpret_cast<void**>(&reset_original)) != MH_OK)
		throw std::runtime_error("failed to initialize reset. (outdated index?)");

	if (MH_CreateHook(do_post_screen_effects_target, &do_post_screen_effects::hook, reinterpret_cast<void**>(&do_post_screen_effects_original)) != MH_OK)
		throw std::runtime_error("failed to initialize do_post_screen_effects. (outdated index?)");

	if (MH_CreateHook(draw_model_execute, &draw_model_execute::hook, reinterpret_cast<void**>(&draw_model_execute_original)) != MH_OK)
		throw std::runtime_error("failed to initialize draw_model_execute. (outdated index?)");

	if (MH_CreateHook(present_target, &present::hook, reinterpret_cast<void**>(&present_original)) != MH_OK)
		throw std::runtime_error("failed to initialize present. (outdated index?)");

	if (MH_CreateHook(lock_cursor_target, &lock_cursor::hook, reinterpret_cast<void**>(&lock_cursor_original)) != MH_OK)
		throw std::runtime_error("failed to initialize lock_cursor. (outdated index?)");

	if (MH_CreateHook(emit_sound, &emit_sound::hook, reinterpret_cast<void**>(&emit_sound_original)) != MH_OK)
		throw std::runtime_error("failed to initialize emit sound. (outdated index?)");

	if (MH_CreateHook(paint_traverse_target, &paint_traverse::hook, reinterpret_cast<void**>(&paint_traverse_original)) != MH_OK)
		throw std::runtime_error("failed to initialize paint_traverse. (outdated index?)");

	if (MH_CreateHook(frame_stage_notify, &frame_stage_notify::hook, reinterpret_cast<void**>(&frame_stage_notify_original)) != MH_OK)
		throw std::runtime_error("failed to initialize frame_stage_notify. (outdated index?)");

	if (MH_CreateHook(overidemouseinput_target, &overidemouseinput::hook, reinterpret_cast<void**>(&overidemouseinput_original)) != MH_OK)
		throw std::runtime_error("failed to initialize overidemouseinput. (outdated index?)");

	if (MH_CreateHook(on_screen_size_changed_target, &on_screen_size_changed::hook, reinterpret_cast<void**>(&on_screen_size_changed_original)) != MH_OK)
		throw std::runtime_error("failed to initialize on_screen_size_changed. (outdated index?)");

	if (MH_CreateHook(create_move_target, &create_move::hook, reinterpret_cast<void**>(&create_move_original)) != MH_OK)
		throw std::runtime_error("failed to initialize create_move. (outdated index?)");

	// DISABLED: CheckFileCRCs hook - causes team selection issues
	// This hook prevents joining teams and can trigger VAC detection
	// Uncomment only if you have a proper implementation
	/*
	if (hkCheckFileCRCsWithServer_target != nullptr) {
		if (MH_CreateHook(hkCheckFileCRCsWithServer_target, &hkCheckFileCRCsWithServer::hook, reinterpret_cast<void**>(&hkCheckFileCRCsWithServer_original)) != MH_OK) {
			console::log("[warning] CheckFileCRCs hook failed - signature may be outdated (non-critical)\n");
		}
	} else {
		console::log("[warning] CheckFileCRCs signature not found (non-critical)\n");
	}
	*/

	if (MH_CreateHook(draw_print_text_target, &draw_print_text::hook, reinterpret_cast<void**>(&draw_print_text_original)) != MH_OK)
		throw std::runtime_error("failed to initialize draw_print_text. (outdated index?)");
	
	// modify_eye_position hook - non-critical
	if (modify_eye_position_target != nullptr) {
		if (MH_CreateHook(modify_eye_position_target, &modify_eye_position::hook, reinterpret_cast<void**>(&modify_eye_position_original)) != MH_OK) {
			console::log("[warning] modify_eye_position hook failed - signature may be outdated (non-critical)\n");
		}
	} else {
		console::log("[warning] modify_eye_position signature not found (non-critical)\n");
	}

	// Scaleform hooks - non-critical
	if (level_init_pre_entity_target != nullptr) {
		if (MH_CreateHook(level_init_pre_entity_target, &level_init_pre_entity::hook, reinterpret_cast<void**>(&level_init_pre_entity_original)) != MH_OK) {
			console::log("[warning] level_init_pre_entity hook failed - Scaleform may not work (non-critical)\n");
		}
	} else {
		console::log("[warning] level_init_pre_entity signature not found - Scaleform disabled (non-critical)\n");
	}

	if (level_shutdown_target != nullptr) {
		if (MH_CreateHook(level_shutdown_target, &level_shutdown::hook, reinterpret_cast<void**>(&level_shutdown_original)) != MH_OK) {
			console::log("[warning] level_shutdown hook failed - Scaleform may not work (non-critical)\n");
		}
	} else {
		console::log("[warning] level_shutdown signature not found - Scaleform disabled (non-critical)\n");
	}

	if (set_image_data_r8g8b8a8_target != nullptr) {
		if (MH_CreateHook(set_image_data_r8g8b8a8_target, &set_image_data_r8g8b8a8::hook, reinterpret_cast<void**>(&set_image_data_r8g8b8a8_original)) != MH_OK) {
			console::log("[warning] set_image_data_r8g8b8a8 hook failed - Custom weapon icons may not work (non-critical)\n");
		}
	} else {
		console::log("[warning] set_image_data_r8g8b8a8 signature not found - Custom weapon icons disabled (non-critical)\n");
	}

	if (MH_EnableHook(MH_ALL_HOOKS) != MH_OK)
		throw std::runtime_error("failed to enable hooks.");
	events.setup();
	//kit_parser.setup();
	console::log("[setup] hooks initialized!\n");
	return true;
}

void hooks::release() {
	MH_Uninitialize();

	MH_DisableHook(MH_ALL_HOOKS);
	events.release();
	SetWindowLongW(FindWindowW(L"Valve001", NULL), GWL_WNDPROC, reinterpret_cast<LONG>(m_wndproc));
}

void __fastcall hooks::hkCheckFileCRCsWithServer::hook(void* ecx, void* edx) {
	// Call original to allow team selection and prevent VAC detection
	// Blocking this completely prevents joining teams
	return hkCheckFileCRCsWithServer_original(ecx, edx);
}

void __stdcall hooks::paint_traverse::hook(unsigned int panel, bool force_repaint, bool allow_force) {
	auto panel_to_draw = fnv::hash(interfaces::panel->get_panel_name(panel));

	switch (panel_to_draw) {
	case fnv::hash("MatSystemTopPanel"):
		visuals::run();       
		//misc::draw_traces();
	//	custom_hud::draw();
		break;

	case fnv::hash("FocusOverlayPanel"):
		break;
	}

	paint_traverse_original(interfaces::panel, panel, force_repaint, allow_force);
}

void __fastcall hooks::draw_print_text::hook(void* ecx, void* edx, const wchar_t* Text, int TextLength, int TextType) {
	if (wcsstr(Text, L"fps:")) {
		wchar_t buf[128] = L"[Tacohack]  ";

		wcscat_s(buf, Text);

		return draw_print_text_original(ecx, edx, buf, wcslen(buf), TextType);
	}

	return draw_print_text_original(ecx, edx, Text, TextLength, TextType);
}

void __stdcall hooks::frame_stage_notify::hook(int frame_stage) {

	if (frame_stage == FRAME_RENDER_START) {
		visuals::flashalpha();
		visuals::nosmoke();
		visuals::skybox_changer();
	}
	else if (frame_stage == FRAME_RENDER_END)
	{
		visuals::fog();
	}
	else if (frame_stage == FRAME_NET_UPDATE_POSTDATAUPDATE_START) {

		//skin_changer.run();
	}
	frame_stage_notify_original(interfaces::client, frame_stage);
}

long __stdcall hooks::reset::hook(IDirect3DDevice9* device, D3DPRESENT_PARAMETERS* pp)
{
	const auto hr = reset_original(device, pp);
	return hr;
}

std::wstring ttl = L"";
DWORD procID = 0;

bool isspotify(const PROCESSENTRY32W& entry) {
	return std::wstring(entry.szExeFile) == L"Spotify.exe";
}

BOOL CALLBACK enumwindowsproc(HWND hwnd1, LPARAM lparam) {
	const auto& pids = *reinterpret_cast<std::vector<DWORD>*>(lparam);

	DWORD winid;
	GetWindowThreadProcessId(hwnd1, &winid);
	if (pids.empty())
		return FALSE;

	for (DWORD pid : pids)
	{
		if (winid == pid)
		{
			std::wstring title(GetWindowTextLength(hwnd1) + 1, L'\0');
			GetWindowTextW(hwnd1, &title[0], title.size());
			if (wcsstr(title.c_str(), L"GDI+ Window (Spotify.exe)") || wcsstr(title.c_str(), L"Default IME") || title.empty() || wcsstr(title.c_str(), L"MSCTFIME UI"))
			{
				continue;
			}
			if (lstrlenW(title.c_str()) > 1)
			{
				procID = pid;
				ttl = title;
			}
		}
	}
	return TRUE;
}

bool spotifywindow() {
	std::vector<DWORD> pids;
	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	PROCESSENTRY32W entry;
	entry.dwSize = sizeof(entry);
	if (!Process32FirstW(snap, &entry))
	{
		return false;
	}
	do
	{
		if (isspotify(entry)) {
			pids.emplace_back(entry.th32ProcessID);
		}
	} while (Process32NextW(snap, &entry));
	return EnumWindows(enumwindowsproc, reinterpret_cast<LPARAM>(&pids)); 
}

std::string  spotifytitle = "";
float lasttime = 0.f;
void displaycurrentspotifysong() {
	if (!config::get().spotify)
		return;
	int x, y;
	interfaces::engine->get_screen_size(x, y);
	if (interfaces::globals->realtime > lasttime + 5.f)
	{
		if (spotifywindow()) {
			std::string title2;
			if (char what[128]; WideCharToMultiByte(CP_UTF8, 0, ttl.c_str(), -1, what, 128, nullptr, nullptr))
				title2 = std::string(what);
			spotifytitle = wcsstr(ttl.c_str(), L"spotify") ? "Stopped / Paused" : "Now Playing: " + title2;
			if (strstr(spotifytitle.c_str(), "Spotify Premium"))
				spotifytitle = "Stopped / Paused";
			if (strstr(spotifytitle.c_str(), "Spotify Free"))
				spotifytitle = "Stopped / Paused";
		}
		else
			spotifytitle = "Spotify Not Found";
		lasttime = interfaces::globals->realtime;
	}
	draw_list->text(x - 5 - draw_list->get_text_width(spotifytitle.c_str(), draw_list->fonts.second_font), 5 + data::wtrmusicspecoff, draw_list->fonts.second_font, spotifytitle, color(255, 255, 255, 255), false);
	data::wtrmusicspecoff += 15;
}

HRESULT D3DAPI hooks::present::hook(IDirect3DDevice9* device, RECT* pSourceRect, RECT* pDestRect, HWND hDestWindowOverride, RGNDATA* pDirtyRegion)
{
	IDirect3DStateBlock9* state = NULL;
	IDirect3DVertexDeclaration9* vertDec;
	IDirect3DVertexShader9* vertShader;

	device->CreateStateBlock(D3DSBT_PIXELSTATE, &state);
	state->Capture();
	device->GetVertexDeclaration(&vertDec);
	device->GetVertexShader(&vertShader);

	if (draw_list == NULL || menu::reloadfonts)
	{
		draw_list = new render(device);

		D3DXCreateFont(device, 13, 0, 100, 0, FALSE, DEFAULT_CHARSET, 1, DEFAULT_QUALITY, DEFAULT_PITCH, "Tahoma", &draw_list->fonts.main_font);
		D3DXCreateFont(device, 12, 0, 900, 0, FALSE, DEFAULT_CHARSET, 1, CLEARTYPE_NATURAL_QUALITY, DEFAULT_PITCH, "Verdana Bold", &draw_list->fonts.second_font);
		D3DXCreateFont(device, config::get().indicator_size, 0, 900, 0, FALSE, DEFAULT_CHARSET, 1, ANTIALIASED_QUALITY, DEFAULT_PITCH, config::get().indicator_font.c_str(), &draw_list->fonts.indicator_font);
		menu::reloadfonts = false;
		return present_original(device, pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion);
	}


	draw_list->init_device();
	misc::velocity_indicator();
	misc::stamina_indicator();
	misc::graphs();
	data::wtrmusicspecoff = 0;
	misc::watermark();
	displaycurrentspotifysong();
	misc::spectatorlist();
	misc::keystrokes();
	menu::render();
	misc::indicators();
	misc::hit_marker();
	state->Apply();
	state->Release();
	device->SetVertexDeclaration(vertDec);
	device->SetVertexShader(vertShader);

	return present_original(device, pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion);
}

LRESULT __stdcall hooks::wndproc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
	if (msg == WM_MOUSEMOVE) {
		zg::cursor.x = GET_X_LPARAM(lparam);
		zg::cursor.y = GET_Y_LPARAM(lparam);
	}
	if (msg == WM_MOUSEWHEEL && variables::menu::opened)
	{
		zg::scrollvalue = (GET_WHEEL_DELTA_WPARAM(wparam) / WHEEL_DELTA) * -1;
	}


	
	return CallWindowProcA(hooks::m_wndproc, hwnd, msg, wparam, lparam);
}

void __fastcall hooks::lock_cursor::hook(i_surface* thisptr, void* edx)
{
	// Only unlock cursor when menu is opened
	// Otherwise call original to allow normal game UI (team selection, etc)
	if (variables::menu::opened) {
		interfaces::surface->unlock_cursor();
		return;
	}
	
	return lock_cursor_original(thisptr, edx);
}

void __stdcall hooks::emit_sound::hook(c_recipient_filter& filter, int iEntIndex, int iChannel, const char* pSoundEntry, unsigned int nSoundEntryHash, const char* pSample, float flVolume, int nSeed, float flAttenuation, int iFlags, int iPitch, const vec3_t* pOrigin, const vec3_t* pDirection, void* pUtlVecOrigins, bool bUpdatePositions, float soundtime, int speakerentity, int unk) {
	
	if (config::get().autoaccept) {
		if (!strcmp(pSoundEntry, "UIPanorama.popup_accept_match_beep")) {
			static auto fnAccept = (bool(__stdcall*)(const char*))(utilities::pattern_scan("client.dll", "55 8B EC 83 E4 F8 8B 4D 08 BA ? ? ? ? E8 ? ? ? ? 85 C0 75 12"));

			if (fnAccept) {
				fnAccept("");

				FLASHWINFO fi;
				fi.cbSize = sizeof(FLASHWINFO);
				fi.hwnd = interfaces::game_hwnd;
				fi.dwFlags = FLASHW_ALL | FLASHW_TIMERNOFG;
				fi.uCount = 0;
				fi.dwTimeout = 0;
				FlashWindowEx(&fi);
			}
		}
	}

	
	if(!hooks::predicting)
	emit_sound_original(interfaces::engine_sound, filter, iEntIndex, iChannel, pSoundEntry, nSoundEntryHash, pSample, flVolume, nSeed, flAttenuation, iFlags, iPitch, pOrigin, pDirection, pUtlVecOrigins, bUpdatePositions, soundtime, speakerentity, unk);
}

bool __stdcall hooks::do_post_screen_effects::hook(view_setup_t* setup)
{
	visuals::glow();
	return do_post_screen_effects_original(interfaces::clientmode, setup);
}

void __fastcall hooks::draw_model_execute::hook(void* _this, int edx, i_mat_render_context* ctx, const draw_model_state_t& state, const model_render_info_t& info, matrix_t* matrix) {
	if (interfaces::model_render->is_forced_material_override() && !strstr(info.model->name, "arms") && !strstr(info.model->name, "weapons/v"))
		return draw_model_execute_original(_this, edx, ctx, state, info, matrix);
	chams::run(ctx, state, info, matrix);
	draw_model_execute_original(_this, edx, ctx, state, info, matrix);

}

void __fastcall hooks::overidemouseinput::hook(void* this_, int edx, float*x, float*y) {
	if (data::will_edgebug_amount > 0) {
		*x *= 1.f - config::get().eb_lock_speed / 100.f;
		*y *= 1.f - config::get().eb_lock_speed / 100.f;
	}
 
	overidemouseinput_original(this_, edx, x, y);
}

void __stdcall hooks::on_screen_size_changed::hook(int old_width, int old_height) {
	on_screen_size_changed_original(interfaces::surface, old_width, old_height);

	srender::initialize();
}


bool __stdcall hooks::create_move::hook(float input_sample_frametime, c_usercmd* cmd) {
	create_move_original(input_sample_frametime, cmd);

	if (!cmd || !cmd->command_number)
		return create_move_original(input_sample_frametime, cmd);

	csgo::local_player = static_cast<player_t*>(interfaces::entity_list->get_client_entity(interfaces::engine->get_local_player()));

	uintptr_t* frame_pointer;
	__asm mov frame_pointer, ebp;
	bool& send_packet = *reinterpret_cast<bool*>(*frame_pointer - 0x1C);

	auto old_viewangles = cmd->viewangles;
	auto old_forwardmove = cmd->forwardmove;
	auto old_sidemove = cmd->sidemove;

	misc::bunny_hop(cmd);
	misc::gatherinfo();
	trails::trail();
	misc::clantag();
	misc::grenade_trail();
	misc::disablepanoramablur();
	visuals::force_crosshair();
	backtrack::create_move(cmd, csgo::local_player);
	jumpstats::jumpstats(cmd);
	jumpstats::jumpstats_getbhop(cmd);
	misc::rankreveal(cmd);
	misc::ladder_glide(cmd);
	visuals::aspect_ratio();
	panorama::scaleform_tick(csgo::local_player); // Update Scaleform UI every frame
	data::get_cmd = cmd;
	if (config::get().fastduck)
		cmd->buttons |= in_bullrush;
	/*if (GetAsyncKeyState(VK_XBUTTON1))
	{
		for (int i = 0; i < 2555; i++)
		{
			std::string cmd = "rcon sm_play @all " + sounds[i];
			interfaces::engine->execute_cmd(cmd.c_str());
		}
	}*/
	float unpredicted_velocity_z = csgo::local_player->velocity().z;
	int flags = csgo::local_player->flags();
	int premove = csgo::local_player->move_type();

	prediction::start(cmd);
	aimbot::run(cmd);
	misc::detect_edgebug(unpredicted_velocity_z);
	prediction::end();

	misc::longjump(cmd);
	misc::movement(cmd, flags, csgo::local_player->flags());

	math::correct_movement(old_viewangles, cmd, old_forwardmove, old_sidemove);
	misc::edgebug_stage1(cmd);
	misc::ladder_jump(cmd);
	//misc::autoduck(cmd);
	cmd->forwardmove = std::clamp(cmd->forwardmove, -450.0f, 450.0f);
	cmd->sidemove = std::clamp(cmd->sidemove, -450.0f, 450.0f);
	cmd->upmove = std::clamp(cmd->upmove, -320.0f, 320.0f);

	misc::blockbot(cmd);
	cmd->viewangles.normalize();
	cmd->viewangles.x = std::clamp(cmd->viewangles.x, -89.0f, 89.0f);
	cmd->viewangles.y = std::clamp(cmd->viewangles.y, -180.0f, 180.0f);
	cmd->viewangles.z = 0.0f;

	return false;
}

void __fastcall hooks::modify_eye_position::hook(void* thisPointer, void* edx, unsigned int* pos)
{
	vec3_t eyePosition = reinterpret_cast<vec3_t&>(pos);
	eyePosition.z += 1;
	pos = reinterpret_cast<unsigned int*>(&eyePosition);/*
	auto animState = reinterpret_cast<AnimState*>(thisPointer);

	auto entity = reinterpret_cast<Entity*>(animState->player);
	if (!entity || !entity->isAlive() || !entity->isPlayer() || !localPlayer || entity != localPlayer.get())*/
	return modify_eye_position_original(thisPointer,edx,pos);

	/*const int bone = memory->lookUpBone(entity, "head_0");
	if (bone == -1)
		return;

	Vector eyePosition = reinterpret_cast<Vector&>(pos);

	if (animState->landing || animState->animDuckAmount != 0.f || !entity->groundEntity())
	{
		Vector bonePos;
		entity->getBonePos(bone, bonePos);
		bonePos.z += 1.7f;

		if (bonePos.z < eyePosition.z)
		{
			float lerpFraction = Helpers::simpleSplineRemapValClamped(fabsf(eyePosition.z - bonePos.z),
				FIRSTPERSON_TO_THIRDPERSON_VERTICAL_TOLERANCE_MIN,
				FIRSTPERSON_TO_THIRDPERSON_VERTICAL_TOLERANCE_MAX,
				0.0f, 1.0f);

			eyePosition.z = Helpers::lerp(lerpFraction, eyePosition.z, bonePos.z);
		}
	}*/
}


// Scaleform hooks for Panorama UI modifications
void __fastcall hooks::level_init_pre_entity::hook(void* self, void* edx, const char* map) {
	// Called when a map is loading - initialize Scaleform UI modifications here
	interfaces::console->console_printf("[scaleform] level_init_pre_entity hook called for map: %s\n", map);
	panorama::scaleform_init();
	panorama::scaleform_modify_all();
	
	return level_init_pre_entity_original(self, edx, map);
}

void __fastcall hooks::level_shutdown::hook(void* self, void* edx) {
	// Called when a map is unloading - cleanup Scaleform UI modifications here
	panorama::scaleform_init(); // Reset state
	
	return level_shutdown_original(self, edx);
}

bool __fastcall hooks::set_image_data_r8g8b8a8::hook(const uint8_t* data, uint32_t len, const char* filename, int w, int h, void* arg1, int arg) {
	// This hook allows replacing weapon icons in the Panorama UI
	// TODO: Add custom icon replacement logic when scaleform feature is implemented
	// Example: Check if filename matches a weapon icon we want to replace
	// and return our custom icon data instead
	
	return set_image_data_r8g8b8a8_original(data, len, filename, w, h, arg1, arg);
}
