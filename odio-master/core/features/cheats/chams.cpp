#include "../features.hpp"
#include "../../config/config.h"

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

extern hooks::draw_model_execute::fn draw_model_execute_original;

void chams::run(i_mat_render_context* ctx, const draw_model_state_t& state, const model_render_info_t& info, matrix_t* matrix) {
	if (!csgo::local_player)
		return;

	const auto mdl = info.model;

	if (!mdl)
		return;

	interfaces::console->get_convar("r_drawallrenderables")->set_value(1);

	bool is_player = strstr(mdl->name, "models/player") != nullptr;

	std::vector<std::string> material_list = { "debug/debugambientcube", "debug/debugdrawflat", "models/inventory_items/cologne_prediction/cologne_prediction_glass", "models/inventory_items/dreamhack_trophies/dreamhack_star_blur", "skybox/cs_tibetbk" };
	
	std::string mat = "";

	if (config::get().backtrack_chams_material == material_list.size()) {
		mat = config::get().backtrack_chams_custom;
	}
	else {
		mat = material_list[config::get().backtrack_chams_material];
	}

	i_material* material = interfaces::material_system->find_material(mat.c_str(), TEXTURE_GROUP_MODEL, true, nullptr);
	if (!material) {
		material = interfaces::material_system->find_material("debug/debugambientcube", TEXTURE_GROUP_MODEL, true, nullptr);
	}

	if (is_player) {
		player_t* player = reinterpret_cast<player_t*>(interfaces::entity_list->get_client_entity(info.entity_index));
		if (!player || !player->is_alive() || player->dormant())
			return;

		if (player->team() != csgo::local_player->team()) {
			if (config::get().backtrack_chams && config::get().backtrack && backtrack::records[player->index()].size() > 0) {
				for (int i = 0; i < backtrack::records[player->index()].size(); i++) {

					material->set_material_var_flag(material_var_ignorez, false);
					material->set_material_var_flag(material_var_wireframe, false);

					float h, s, v, a;

					h = (rgbtoh( config::get().backtrack_chams_clr2[0], config::get().backtrack_chams_clr2[1], config::get().backtrack_chams_clr2[2]) - rgbtoh(config::get().backtrack_chams_clr1[0], config::get().backtrack_chams_clr1[1], config::get().backtrack_chams_clr1[2])) / backtrack::records[player->index()].size();
					s = (rgbtos(config::get().backtrack_chams_clr2[0], config::get().backtrack_chams_clr2[1], config::get().backtrack_chams_clr2[2]) - rgbtos(config::get().backtrack_chams_clr1[0], config::get().backtrack_chams_clr1[1], config::get().backtrack_chams_clr1[2])) / backtrack::records[player->index()].size();
					v = (rgbtov(config::get().backtrack_chams_clr2[0], config::get().backtrack_chams_clr2[1], config::get().backtrack_chams_clr2[2]) - rgbtov(config::get().backtrack_chams_clr1[0], config::get().backtrack_chams_clr1[1], config::get().backtrack_chams_clr1[2])) / backtrack::records[player->index()].size();
					a = (config::get().backtrack_chams_clr2[3] - config::get().backtrack_chams_clr1[3]) / backtrack::records[player->index()].size();

					material->alpha_modulate(config::get().backtrack_chams_clr1[3] + (a * i));

					float hh, ss, vv;
					hh = rgbtoh(config::get().backtrack_chams_clr1[0], config::get().backtrack_chams_clr1[1], config::get().backtrack_chams_clr1[2]) + (h * i);
					ss = rgbtos(config::get().backtrack_chams_clr1[0], config::get().backtrack_chams_clr1[1], config::get().backtrack_chams_clr1[2]) + (s * i);
					vv = rgbtov(config::get().backtrack_chams_clr1[0], config::get().backtrack_chams_clr1[1], config::get().backtrack_chams_clr1[2]) + (v * i);
					float doneclr[3] = { fromhsvtor(hh, ss, vv), fromhsvtog(hh, ss, vv), fromhsvtob(hh, ss, vv) };
					material->color_modulate(doneclr[0], doneclr[1], doneclr[2]);
					interfaces::model_render->override_material(material);
					draw_model_execute_original(interfaces::model_render, 0, ctx, state, info, backtrack::records[player->index()][i].m_matrix);
					interfaces::model_render->override_material(nullptr);

				}
			}
			if (config::get().invisible_chams)
			{
				material->set_material_var_flag(material_var_ignorez, true);
				material->set_material_var_flag(material_var_wireframe, false);
				material->alpha_modulate(config::get().invisible_chams_clr[3]);
				material->color_modulate(config::get().invisible_chams_clr[0], config::get().invisible_chams_clr[1], config::get().invisible_chams_clr[2]);
				interfaces::model_render->override_material(material);
				draw_model_execute_original(interfaces::model_render, 0, ctx, state, info, matrix);
				interfaces::model_render->override_material(nullptr);
			}
			if (config::get().visible_chams)
			{
				material->set_material_var_flag(material_var_ignorez, false);
				material->set_material_var_flag(material_var_wireframe, false);
				material->alpha_modulate(config::get().visible_chams_clr[3]);
				material->color_modulate(config::get().visible_chams_clr[0], config::get().visible_chams_clr[1], config::get().visible_chams_clr[2]);
				interfaces::model_render->override_material(material);
				draw_model_execute_original(interfaces::model_render, 0, ctx, state, info, matrix);
			}
		}
	}
}
