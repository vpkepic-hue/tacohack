#pragma once
#include "../../dependencies/utilities/csgo.hpp"
#include "../menu/variables.hpp"

namespace aimbot {
	void run(c_usercmd* cmd);
}

struct fire_bullet_data
{
	fire_bullet_data(const vec3_t& eyePos, player_t* entity)
	{
		src = eyePos;
		filter.skip = entity;
	}

	vec3_t          src;
	trace_t         enter_trace;
	vec3_t          direction;
	trace_filter   filter;
	float           trace_length;
	float           trace_length_remaining;
	float           current_damage;
	int             penetrate_count;
};

namespace autowall {
	bool can_hit_floating_point(const vec3_t& point, const vec3_t& source);
	float damage(const vec3_t& point);
}

#define time_to_ticks(time) static_cast<int>(0.5f + time / interfaces::globals->interval_per_tick)
#define ticks_to_time(ticks) (interfaces::globals->interval_per_tick * ticks)

namespace backtrack
{
	struct c_record
	{
		c_record(int tickcount, vec3_t headpos, vec3_t abs_origin) : m_tickcount(tickcount), m_headpos(headpos), m_abs_origin(abs_origin)
		{}

		int m_tickcount;
		vec3_t m_headpos;
		vec3_t m_abs_origin;
		matrix_t m_matrix[128];
	};

	extern std::vector<c_record> records[65];

	void create_move(c_usercmd* cmd , player_t* lcoal);
}

namespace visuals {
	void glow();
	void flashalpha();
	void nosmoke();
	void run();
	void player_rendering(player_t* entity);
	void fog();
	void oof_arrows(player_t* player);
	void force_crosshair();
	void dropped_weapons(player_t* entity);
	void motion_blur(view_setup_t* setup);
	void bombtimer(player_t* entity);
	void skybox_changer();
	void aspect_ratio();
	inline std::add_pointer_t<const char** _fastcall(const char* playerModelName)> getPlayerViewmodelArmConfigForPlayerModel;
}

namespace misc {
	void draw_traces();
	void autoalign(c_usercmd* cmd);
	void headbounce(c_usercmd* cmd);
	void bunny_hop(c_usercmd* cmd);
	void pixel_surf(c_usercmd* cmd);
	void velocity_indicator();
	void stamina_indicator();
	void disablepanoramablur();
	void graphs();
	void gatherinfo();
	void spectatorlist();
	void detect_edgebug(float unpredicted_velocity);
	void longjump(c_usercmd* cmd);
	void edgebug_stage1(c_usercmd* cmd);
	void movement(c_usercmd* cmd, int unFlags, int preFlags);
	void autoduck(c_usercmd* cmd);
	void ladder_jump(c_usercmd* cmd);
	void clantag();
	void watermark();
	void keystrokes();
	void CheckpointCMOVE(c_usercmd* cmd);
	void hit_info(i_game_event* event);
	void hit_sound(i_game_event* event);
	void hit_marker();
	void indicators();
	void grenade_trail();
	void rankreveal(c_usercmd* cmd);
	void blockbot(c_usercmd* cmd);
	void vote_revealer(i_game_event* event);
	void ladder_glide(c_usercmd* cmd);
	void skyremoval();
	void postprocessremoval();
	void bloomremoval();
	void shadowremoval();
	void swayscaleremoval();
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
		return out_r * 255;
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
		return out_g * 255;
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
		return out_b * 255;
	}
}

namespace trails {
	void trail();
}

namespace chams {
	void run(i_mat_render_context* ctx, const draw_model_state_t& state, const model_render_info_t& info, matrix_t* matrix);
}

namespace data {
	inline int edgebugs;
	inline bool will_edgebug;
	inline int will_edgebug_amount;
	inline bool edgebugged;
	inline float edgebug_ticks_tostop;
	inline int should_duck;
	inline bool should_ps;
	inline float p_zpos;
	inline vec3_t preEbPos;
	inline vec3_t postEbPos;
	inline int wtrmusicspecoff;
	inline c_usercmd* get_cmd;
	extern std::string spotifytitle;

}

namespace jumpstats {
	void jumpstats(c_usercmd* cmd);
	void resetjumpstats();
	void jumpstats_getbhop(c_usercmd* cmd);
}

namespace globalStore {
	inline bool inEB;
	inline int lastEB;
}

namespace custom_hud {
	void draw();
}

