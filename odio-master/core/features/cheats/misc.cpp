#include "../features.hpp"
#include "../../config/config.h"
#include "../../../dependencies/math/math.hpp"
#include "../../../dependencies/utilities/protect.hpp"


void misc::autoalign(c_usercmd* cmd)
{
    if (!config::get().autoalign)
        return;

    if (!csgo::local_player || !csgo::local_player->is_alive() || (csgo::local_player->flags() & fl_onground))
        return;

    if (const auto mt = csgo::local_player->move_type(); mt == movetype_ladder || mt == movetype_noclip)
        return;

    vec3_t wishdir;
    bool done = false;

    if ((cmd->buttons & in_forward) && !(cmd->buttons & in_back) && !(cmd->buttons & in_moveleft) && !(cmd->buttons & in_moveright)) {
        wishdir = { std::cos(DEG2RAD(cmd->viewangles.y)) * 17.f, std::sin(DEG2RAD(cmd->viewangles.y)) * 17.f, 0.f };
        done = true;
    }
    if ((cmd->buttons & in_back) && !(cmd->buttons & in_forward) && !(cmd->buttons & in_moveleft) && !(cmd->buttons & in_moveright)) {
        wishdir = { std::cos(DEG2RAD(cmd->viewangles.y + 180.f)) * 17.f, std::sin(DEG2RAD(cmd->viewangles.y + 180.f)) * 17.f, 0.f };
        done = true;
    }
    if ((cmd->buttons & in_moveleft) && !(cmd->buttons & in_back) && !(cmd->buttons & in_forward) && !(cmd->buttons & in_moveright)) {
        wishdir = { std::cos(DEG2RAD(cmd->viewangles.y + 90.f)) * 17.f, std::sin(DEG2RAD(cmd->viewangles.y + 90.f)) * 17.f, 0.f };
        done = true;
    }
    if ((cmd->buttons & in_moveright) && !(cmd->buttons & in_back) && !(cmd->buttons & in_moveleft) && !(cmd->buttons & in_forward)) {
        wishdir = { std::cos(DEG2RAD(cmd->viewangles.y - 90.f)) * 17.f, std::sin(DEG2RAD(cmd->viewangles.y - 90.f)) * 17.f, 0.f };
        done = true;
    }

    if (!done)
        return;

    const auto startPos = csgo::local_player->origin();
    const auto endPos = startPos + wishdir;

	trace_world_only flt;
    trace_t trace;
	ray_t ray;
	ray.initialize(startPos, endPos);
	trace_filter filter;
	filter.skip = csgo::local_player;
    interfaces::trace_ray->trace_ray(ray, MASK_PLAYERSOLID, &filter, &trace);

    if ((trace.flFraction < 1.f) && (trace.plane.normal.z == 0.f)) {
        vec3_t Angles{ trace.plane.normal.x * -16.005f, trace.plane.normal.y * -16.005f, 0.f };
        const auto endPos2 = startPos + Angles; 
		ray_t ray2;
		trace_t trace2;
		ray2.initialize(startPos, endPos2);
        interfaces::trace_ray->trace_ray(ray2, MASK_PLAYERSOLID, &filter, &trace2);
        if (trace.plane != trace2.plane) {
			vec3_t to_wall = Angles.toAngle();
            float mVel = hypotf(csgo::local_player->velocity().x, csgo::local_player->velocity().y);
			float ideal = RAD2DEG(atanf((cmd->buttons & in_duck ? 4.6775f : 4.5500f) / mVel)) * (2.f * pi_autoalign);
			vec3_t dvelo = csgo::local_player->velocity();
            dvelo.z = 0.f;
			vec3_t velo_angle = dvelo.toAngle();
            vec3_t delta = velo_angle - to_wall;
            delta.normalize();

            if (delta.y >= 0.f)
                to_wall.y += ideal;
            else
                to_wall.y -= ideal;

            float rotation = DEG2RAD(to_wall.y - cmd->viewangles.y);
            float cos_rot = cos(rotation);
            float sin_rot = sin(rotation);

            float forwardmove = cos_rot * 450.f;
            float sidemove = -sin_rot * 450.f;
            cmd->forwardmove = forwardmove;
            cmd->sidemove = sidemove;
        }
    }
}

//https://github.com/voidzer0-development/reflect.codes-source
//https://github.com/notgoodusename/OsirisAndExtra/blob/425fd21655812d8da1ed8be6cbf37c3bda8231ac/Osiris/Hacks/Misc.cpp#L591
int saved_buttons;
int predicted_tickamount;
void misc::pixel_surf(c_usercmd* cmd)
{
	if (!config::get().pixelsurf || !utilities::get_key(config::get().pixelsurf_key, config::get().pixelsurf_key_s))
		return;

	if (csgo::local_player->move_type() == movetype_ladder || csgo::local_player->move_type() == movetype_noclip)
		return;

	if (csgo::local_player->flags() & fl_onground)
		return;

	int ticks_predicted = 0;
	bool found_ps = false;

	prediction::restoreentitytopredictedframe(interfaces::prediction->Split->nCommandsPredicted - 1);

	float og_forwardmove = cmd->forwardmove;
	float og_sidemove = cmd->sidemove;

	for (int i = 0; i <= config::get().ps_ticks; i++) {
		float pre_pred_vel = csgo::local_player->velocity().z;
		int restorebut = cmd->buttons;
		cmd->buttons |= in_duck;

		prediction::start(cmd);
		cmd->buttons = restorebut;
		float post_pred_vel = csgo::local_player->velocity().z;
		int post_pred_flags = csgo::local_player->flags();

		if (csgo::local_player->move_type() == movetype_ladder || (post_pred_flags & fl_onground))
			break;

		if (pre_pred_vel < -6.25 && post_pred_vel < -6.25 && post_pred_vel > pre_pred_vel && !(post_pred_flags & fl_onground)) {
			found_ps = true;
			predicted_tickamount = i;
			saved_buttons = cmd->buttons;
			prediction::end();
			break;
		}
		prediction::end();
	}

	if (found_ps) {
		data::should_ps = true;
		cmd->buttons |= in_duck;
	}
	else {
		if (csgo::local_player->velocity().z == -6.25f || csgo::local_player->velocity().z == -6.f || csgo::local_player->velocity().z == -3.125f) {

			data::should_ps = true;
			cmd->buttons |= in_duck;
		}
		else {
			cmd->forwardmove = og_forwardmove;
			cmd->sidemove = og_sidemove;
			data::should_ps = false;
		}
	}
	if (predicted_tickamount == -1) {

	}
	else {
		--predicted_tickamount;
		cmd->buttons = saved_buttons;
	}
}


void misc::headbounce(c_usercmd* cmd)
{
	if (!config::get().headbounce || !utilities::get_key(config::get().headbounce_key, config::get().headbounce_key_s))
		return;

	if (!csgo::local_player || !csgo::local_player->is_alive() || (csgo::local_player->flags() & fl_onground))
		return;

	if (const auto mt = csgo::local_player->move_type(); mt == movetype_ladder || mt == movetype_noclip)
		return;

	vec3_t wishdir;
	bool done = false;

	if ((cmd->buttons & in_forward) && !(cmd->buttons & in_back) && !(cmd->buttons & in_moveleft) && !(cmd->buttons & in_moveright)) {
		wishdir = { std::cos(DEG2RAD(cmd->viewangles.y)) * 17.f, std::sin(DEG2RAD(cmd->viewangles.y)) * 17.f, 0.f };
		done = true;
	}
	if ((cmd->buttons & in_back) && !(cmd->buttons & in_forward) && !(cmd->buttons & in_moveleft) && !(cmd->buttons & in_moveright)) {
		wishdir = { std::cos(DEG2RAD(cmd->viewangles.y + 180.f)) * 17.f, std::sin(DEG2RAD(cmd->viewangles.y + 180.f)) * 17.f, 0.f };
		done = true;
	}
	if ((cmd->buttons & in_moveleft) && !(cmd->buttons & in_back) && !(cmd->buttons & in_forward) && !(cmd->buttons & in_moveright)) {
		wishdir = { std::cos(DEG2RAD(cmd->viewangles.y + 90.f)) * 17.f, std::sin(DEG2RAD(cmd->viewangles.y + 90.f)) * 17.f, 0.f };
		done = true;
	}
	if ((cmd->buttons & in_moveright) && !(cmd->buttons & in_back) && !(cmd->buttons & in_moveleft) && !(cmd->buttons & in_forward)) {
		wishdir = { std::cos(DEG2RAD(cmd->viewangles.y - 90.f)) * 17.f, std::sin(DEG2RAD(cmd->viewangles.y - 90.f)) * 17.f, 0.f };
		done = true;
	}

	if (!done)
		return;

	const auto startPos = csgo::local_player->abs_origin();
	const auto endPos = startPos + wishdir;

	trace_t trace;
	ray_t ray;
	ray.initialize(startPos, endPos);
	trace_filter filter;
	filter.skip = csgo::local_player;
	interfaces::trace_ray->trace_ray(ray, MASK_PLAYERSOLID, &filter, &trace);

	if ((trace.flFraction < 1.f) && (trace.plane.normal.z == 0.f)) {
		vec3_t Angles{ trace.plane.normal.x * -16.005f, trace.plane.normal.y * -16.005f, 0.f };
		const auto endPos2 = startPos + Angles;
		ray_t ray2;
		trace_t trace2;
		ray2.initialize(startPos, endPos2);
		interfaces::trace_ray->trace_ray(ray2, MASK_PLAYERSOLID, &filter, &trace2);
		if (trace.plane != trace2.plane) {
			vec3_t to_wall = Angles.toAngle();
			float mVel = hypotf(csgo::local_player->velocity().x, csgo::local_player->velocity().y);
			float ideal = RAD2DEG(atanf(29.56f / mVel));
			vec3_t dvelo = csgo::local_player->velocity();
			dvelo.z = 0.f;
			vec3_t velo_angle = dvelo.toAngle();
			vec3_t delta = velo_angle - to_wall;
			delta.normalize();

			if (delta.y >= 0.f)
				to_wall.y += ideal;
			else
				to_wall.y -= ideal;

			float rotation = DEG2RAD(to_wall.y - cmd->viewangles.y);
			float cos_rot = cos(rotation);
			float sin_rot = sin(rotation);

			float forwardmove = cos_rot * 450.f;
			float sidemove = -sin_rot * 450.f;
			cmd->forwardmove = forwardmove;
			cmd->sidemove = sidemove;
		}
	}
}

void misc::bunny_hop(c_usercmd* cmd) {
	if (!config::get().bunnyhop)
		return;

	const int move_type = csgo::local_player->move_type();

	if (config::get().jumpbug && utilities::get_key(config::get().jumpbug_key, config::get().jumpbug_key_s))
		return;
 
	if (move_type == movetype_ladder || move_type == movetype_noclip )
		return;
	static auto bhop = interfaces::console->get_convar("sv_autobunnyhopping");
	if (bhop->get_int() == 1)
		return;
	if (!(csgo::local_player->flags() & fl_onground))
		cmd->buttons &= ~in_jump;
};

void misc::velocity_indicator() {

	static color velo_clr = color(0, 0, 0, 255);
	static color shadow_clr = color(0, 0, 0, 255);

	int velocity; 

	static int lastvelocity = 0;

	static int saved_tick = 0;

	static int saved_tick2 = 0;

	static bool lol;

	static int savedvelocity = 0;

	if (!interfaces::engine->is_connected() || !interfaces::engine->is_in_game() || !csgo::local_player->is_alive() || !csgo::local_player)
	{
		saved_tick = 0;
		saved_tick2 = 0;
		lastvelocity = 0;
		velocity = 0;
		savedvelocity = 0;
		return;
	}

	if (!config::get().velocityind)
		return;

	velocity = round(csgo::local_player->velocity().length_2d());

	int x, y;
	interfaces::engine->get_screen_size(x, y);

	if (csgo::local_player->flags() & fl_onground)
	{
		if (lol)
			lol = false;
	}
	else
	{
		saved_tick2 = interfaces::globals->tick_count;
		if (!lol)
		{
			savedvelocity = velocity;
			lol = true;
		}
	}

	//Only Velocity
	if (config::get().ind_style == 0)
		draw_list->text(x / 2, y - config::get().velocityind_offset, draw_list->fonts.indicator_font, std::to_string(velocity) , velo_clr, true, 1, shadow_clr);
	//show pre for time
	else if (config::get().ind_style == 1)
		draw_list->text(x / 2, y - config::get().velocityind_offset, draw_list->fonts.indicator_font, saved_tick2 + 150 > interfaces::globals->tick_count ? std::to_string(velocity) + " (" + std::to_string(savedvelocity) + ")" : std::to_string(velocity), velo_clr, true, 1, shadow_clr);
	else
	//alaways show pre
		draw_list->text(x / 2, y - config::get().velocityind_offset, draw_list->fonts.indicator_font, std::to_string(velocity) + " (" + std::to_string(savedvelocity) + ")", velo_clr, true, 1, shadow_clr);

	if (saved_tick + 5 < interfaces::globals->tick_count)
	{
		if (config::get().dynamic_velo) {
			if (velocity == 0) {
				if (velocity >= config::get().alpha_velocity_cutoff)
					shadow_clr = color(0, 0, 0, 255);
				velo_clr = color(config::get().even_velo_clr[0] * 255, config::get().even_velo_clr[1] * 255, config::get().even_velo_clr[2] * 255, config::get().even_velo_clr[3] * 255);
			}
			else if (lastvelocity < velocity) {
				shadow_clr = color(0, 0, 0, 255);
				velo_clr = color(config::get().plus_velo_clr[0] * 255, config::get().plus_velo_clr[1] * 255, config::get().plus_velo_clr[2] * 255, config::get().plus_velo_clr[3] * 255);
				
				if (velocity > 295) {
					shadow_clr = color(0, 0, 0, 255);
					velo_clr = color(config::get().ultra_velo_clr[0] * 255, config::get().ultra_velo_clr[1] * 255, config::get().ultra_velo_clr[2] * 255, config::get().ultra_velo_clr[3] * 255);
				}
			}
			else if (lastvelocity > velocity) {
				shadow_clr = color(0, 0, 0, 255);
				velo_clr = color(config::get().minus_velo_clr[0] * 255, config::get().minus_velo_clr[1] * 255, config::get().minus_velo_clr[2] * 255, config::get().minus_velo_clr[3] * 255);
			}
		}
		else {
			shadow_clr = color(0, 0, 0, 255);
			velo_clr = color(config::get().velo_clr[0] * 255, config::get().velo_clr[1] * 255, config::get().velo_clr[2] * 255, config::get().velo_clr[3] * 255);
		}

		if (config::get().rainbow_velocity) {
			velo_clr = color(fromhsvtor(velocity * 0.0016f, 1.f, 1.f), fromhsvtog(velocity * 0.0016f, 1.f, 1.f), fromhsvtob(velocity * 0.0016f, 1.f, 1.f), 255);
		}


		if (config::get().alpha_velocity) {
			if (velocity >= config::get().alpha_velocity_cutoff) {
				velo_clr = color(velo_clr.r, velo_clr.g, velo_clr.b, 255);
				shadow_clr = color(0, 0, 0, 255);
			}
			else {
				velo_clr = color(velo_clr.r, velo_clr.g, velo_clr.b, (velocity * (255 / config::get().alpha_velocity_cutoff)));
				shadow_clr = color(0, 0, 0, (velocity * (255 / config::get().alpha_velocity_cutoff)));
			}
		}

		lastvelocity = velocity;
		saved_tick = interfaces::globals->tick_count;
	}
}

void misc::stamina_indicator() {
	if (!interfaces::engine->is_connected() || !interfaces::engine->is_in_game() || !csgo::local_player->is_alive() || !csgo::local_player)
		return;

	static color stamina_clr = color(config::get().stamina_clr[0] * 255, config::get().stamina_clr[1] * 255, config::get().stamina_clr[2] * 255, config::get().stamina_clr[3] * 255);
	static color shadow_clr = color(0, 0, 0, 255);

	static int saved_tick2 = 0;

	static bool lol;

	static std::string savedstamina;

	if (!config::get().staminaind)
		return;

	float stamina = csgo::local_player->stamina();
	char buffer[64];
	sprintf_s(buffer, "%.1f", stamina);

	 std::string stamina_ = buffer;

	int x, y;
	interfaces::engine->get_screen_size(x, y);

	if (csgo::local_player->flags() & fl_onground)
	{
		if (lol) {
			savedstamina = stamina_;
			lol = false;
		}
	}
	else
	{
		saved_tick2 = interfaces::globals->tick_count;
		if (!lol)
		{
			savedstamina = stamina_;
			lol = true;
		}
	}

	int alpha;
	if (config::get().alpha_stamina) {
		alpha = stamina * (255 / 32.5);
	}
	else {
		alpha = 255;
	}
	stamina_clr = color(stamina_clr.r, stamina_clr.g, stamina_clr.b, alpha);
	shadow_clr = color(0, 0, 0, alpha);

	//Only stamina
	if (config::get().ind_style == 0)
		draw_list->text(x / 2, y - config::get().staminaind_offset, draw_list->fonts.indicator_font, stamina_, stamina_clr, true, 1, shadow_clr);
	//show pre for time
	else if (config::get().ind_style == 1)
		draw_list->text(x / 2, y - config::get().staminaind_offset, draw_list->fonts.indicator_font, saved_tick2 + 150 > interfaces::globals->tick_count ? stamina_ + " (" + savedstamina + ")" : stamina_, stamina_clr, true, 1, shadow_clr);
	else
		//alaways show pre
		draw_list->text(x / 2, y - config::get().staminaind_offset, draw_list->fonts.indicator_font, stamina_ + " (" + savedstamina + ")", stamina_clr, true, 1, shadow_clr);
}

void misc::disablepanoramablur() {
	interfaces::console->get_convar("@panorama_disable_blur")->set_value(config::get().disablepanoramablur);
}

//velocity
std::vector<int> velocity_history;
const int velocity_max_items = 275;
const int velocity_max_speed = 365;
const int velocity_graph_height = 100;

//stamina
std::vector<int> stamina_history;
const int stamina_max_items = 275;
const int stamina_max_speed = 365;
const int stamina_graph_height = 175;

void misc::gatherinfo() {
	if (!interfaces::engine->is_connected() || !interfaces::engine->is_in_game() || !csgo::local_player->is_alive() || !csgo::local_player)
		return;

	//velocity
	const vec3_t velocity = csgo::local_player->velocity();
	const int speed = floor(min((double)10000, sqrt(pow(velocity.x, 2) + pow(velocity.y, 2)) + 0.5));

	velocity_history.push_back(speed);

	if (velocity_history.size() > velocity_max_items) {
		velocity_history.erase(velocity_history.begin());
	}

	//stamina
	const float stamina = csgo::local_player->stamina();

	stamina_history.push_back(stamina);

	if (stamina_history.size() > stamina_max_items) {
		stamina_history.erase(stamina_history.begin());
	}
}

void misc::graphs() {
	if (!interfaces::engine->is_connected() || !interfaces::engine->is_in_game() || !csgo::local_player->is_alive() || !csgo::local_player)
		return;

	auto test = 200;
	int xx, yy;
	interfaces::surface->get_screen_size(xx, yy);

	if (config::get().staminagraph) {
		int index2 = -1;
		int last_speed2 = -1;
		for (const auto& speed2 : stamina_history) {
			index2++;

			if (index2 != 0) {
				int cur_x2 = (index2 / (float)stamina_max_items) * config::get().graph_w + xx / 2 - (config::get().graph_w / 2);
				int last_x2 = ((index2 - 1) / (float)stamina_max_items) * config::get().graph_w + xx / 2 - (config::get().graph_w / 2);

				int cur_y2 = sqrt((((speed2 / (float)stamina_max_speed) * stamina_graph_height) - config::get().graph_y) * (((speed2 / (float)stamina_max_speed) * stamina_graph_height) - config::get().graph_y));
				int last_y2 = sqrt((((last_speed2 / (float)stamina_max_speed) * stamina_graph_height) - config::get().graph_y) * (((last_speed2 / (float)stamina_max_speed) * stamina_graph_height) - config::get().graph_y));

				if (index2 < 80) {
					test = unsigned char(index2 * 3);
				}
				if (index2 > 195) {
					test = unsigned char(3 * (-index2 + 275));
				}

				draw_list->line_init(last_x2, last_y2, cur_x2, cur_y2, color(config::get().stamina_graph_clr[0] * 255, config::get().stamina_graph_clr[1] * 255, config::get().stamina_graph_clr[2] * 255, test));
			}

			last_speed2 = speed2;
		}
	}

	if (config::get().velocitygraph) {
		int index = -1;
		int last_speed = -1;
		for (const auto& speed : velocity_history) {
			index++;

			if (index != 0) {
				int cur_x = (index / (float)velocity_max_items) * config::get().graph_w + xx / 2 - (config::get().graph_w / 2);
				int last_x = ((index - 1) / (float)velocity_max_items) * config::get().graph_w + xx / 2 - (config::get().graph_w / 2);

				int cur_y = sqrt((((speed / (float)velocity_max_speed) * velocity_graph_height) - config::get().graph_y) * (((speed / (float)velocity_max_speed) * velocity_graph_height) - config::get().graph_y));
				int last_y = sqrt((((last_speed / (float)velocity_max_speed) * velocity_graph_height) - config::get().graph_y) * (((last_speed / (float)velocity_max_speed) * velocity_graph_height) - config::get().graph_y));

				if (index < 80) {
					test = unsigned char(index * 3);
				}

				if (index > 195) {
					test = unsigned char(3 * (-index + 275));
				}
					
				draw_list->line_init(last_x, last_y, cur_x, cur_y, color(config::get().velocity_graph_clr[0] * 255, config::get().velocity_graph_clr[1] * 255, config::get().velocity_graph_clr[2] * 255, test));
			}

			last_speed = speed;
		}
	}
}

void misc::spectatorlist() {
	if (!config::get().spectatorlist)
		return;
	
	static int spectators = 0;
	static int text_width = 100;
	
	if (!csgo::local_player || !csgo::local_player->is_alive() || !interfaces::engine->is_in_game()) 
		return;

	if (config::get().spectatorlist_y == -1) {
		interfaces::engine->get_screen_size(config::get().spectatorlist_x, config::get().spectatorlist_y);
		config::get().spectatorlist_y = -15 + config::get().spectatorlist_y / 2;
		config::get().spectatorlist_x = 8;
	}

	config::get().spectatorlist_w = text_width;
	config::get().spectatorlist_h = 15 + spectators * 15;

	color spectatorlist_gradient_top_clr = color(config::get().spectatorlist_gradient_top_clr[0] * 255, config::get().spectatorlist_gradient_top_clr[1] * 255, config::get().spectatorlist_gradient_top_clr[2] * 255, config::get().spectatorlist_gradient_top_clr[3] * 255);
	color spectatorlist_gradient_bottom_clr = color(config::get().spectatorlist_gradient_bottom_clr[0] * 255, config::get().spectatorlist_gradient_bottom_clr[1] * 255, config::get().spectatorlist_gradient_bottom_clr[2] * 255, config::get().spectatorlist_gradient_bottom_clr[3] * 255);
	color spectatorlist_text_clr = color(config::get().spectatorlist_text_clr[0] * 255, config::get().spectatorlist_text_clr[1] * 255, config::get().spectatorlist_text_clr[2] * 255, config::get().spectatorlist_text_clr[3] * 255);
	
        std::vector<std::string> choices = {
            "Spectators",
            "spectators",
            "SPECTATORS"
        };

    	draw_list->gradient_vertical_init(config::get().spectatorlist_x, config::get().spectatorlist_y, config::get().spectatorlist_w, config::get().spectatorlist_h, spectatorlist_gradient_top_clr, spectatorlist_gradient_bottom_clr);
    	draw_list->text(config::get().spectatorlist_x + config::get().spectatorlist_w * 0.5, config::get().spectatorlist_y + 2, draw_list->fonts.tahoma, choices[config::get().speccapitalization],  spectatorlist_text_clr, true);
	
	spectators = 0;
	text_width = 100;

	for (int i = 1; i <= interfaces::globals->max_clients; ++i) {

		auto player = reinterpret_cast<player_t*>(interfaces::entity_list->get_client_entity(i));

		if (!player)
			continue;

		player_info_t info;
		interfaces::engine->get_player_info(i, &info);

		auto observer_target = player->observer_target();

		if (!observer_target)
			continue;

		auto spectated_player = reinterpret_cast<player_t*>(interfaces::entity_list->get_client_entity_handle(observer_target));

		if (!spectated_player)
			continue;

		if (player->is_alive() || player->dormant())
			continue;

		player_info_t spectated_player_info;

		interfaces::engine->get_player_info(spectated_player->index(), &spectated_player_info);

		char spectate_buffer[1024];
		sprintf_s(spectate_buffer, "%s -> %s", info.name, spectated_player_info.name);

		if (draw_list->get_text_width(spectate_buffer, draw_list->fonts.tahoma) > text_width)
			text_width = draw_list->get_text_width(spectate_buffer, draw_list->fonts.tahoma) + 5;

		color spectatorlist_nospec_clr = color(config::get().spectatorlist_nospec_clr[0] * 255, config::get().spectatorlist_nospec_clr[1] * 255, config::get().spectatorlist_nospec_clr[2] * 255, config::get().spectatorlist_nospec_clr[3] * 255);
		color spectatorlist_yesspec_clr = color(config::get().spectatorlist_yesspec_clr[0] * 255, config::get().spectatorlist_yesspec_clr[1] * 255, config::get().spectatorlist_yesspec_clr[2] * 255, config::get().spectatorlist_yesspec_clr[3] * 255);
		draw_list->text(config::get().spectatorlist_x + 3, 15 + config::get().spectatorlist_y + (spectators * 15) + 1, draw_list->fonts.tahoma, spectate_buffer, spectated_player == csgo::local_player ? spectatorlist_yesspec_clr : spectatorlist_nospec_clr, false);
		spectators++;
    }    
}
/*
bool eb_check() {
	static convar* sv_gravity = interfaces::console->get_convar("sv_gravity");
	float edgebugZVel =
		(sv_gravity->get_float() * 0.5f * interfaces::globals->interval_per_tick);

	return data::old_velocity.z < -edgebugZVel && round(csgo::local_player->velocity().z) == -round(edgebugZVel) && csgo::local_player->move_type() != movetype_ladder;
}*/

void misc::detect_edgebug(float unpredicted_velocity) {

	if (!interfaces::engine->is_connected() || !interfaces::engine->is_in_game() || !csgo::local_player)
		return;

	const int move_type = csgo::local_player->move_type();

	if (move_type == movetype_ladder || move_type == movetype_noclip || move_type == movetype_observer)
		return;

	if (!(floor(unpredicted_velocity) >= -7 || floor(csgo::local_player->velocity().z) != -7 || (csgo::local_player->flags() & fl_onground)))
	{
		data::edgebugged = true;
		data::edgebugs++;

		if (config::get().edgebugeffect) {
			csgo::local_player->m_flHealthShotBoostExpirationTime() = interfaces::globals->cur_time + 0.5f;
			interfaces::surface->play_sound("survival/money_collect_01.wav");
		}

		if (config::get().edgebugdetection) {
			interfaces::chat->chatprintf(0, 0, " \x0COdio \x08| \x01 Edgebugged \x01[\x0C%i\x01]", data::edgebugs);

		}

		else
			data::edgebugged = false;
	}
}

void misc::longjump(c_usercmd* cmd) {
	static int saved_tick_count;
	static bool get_tick_count;
	static bool dolj;

	if (!csgo::local_player || !csgo::local_player->is_alive()) {
		saved_tick_count = 0;
		return;
	}
	if (interfaces::globals->tick_count - saved_tick_count > 2)
	{
		dolj = false;
	}
	else
	{
		dolj = true;
	}

	if (dolj && !(csgo::local_player->flags() & fl_onground))
	{
		cmd->buttons |= in_duck;
	}

	if (!config::get().ljbind || !utilities::get_key(config::get().ljbind_key, config::get().ljbind_key_s))
		return;

	const int move_type = csgo::local_player->move_type();
	if (move_type == movetype_ladder || move_type == movetype_noclip || move_type == movetype_observer) {
		return;
	}

	if (csgo::local_player->flags() & fl_onground)
	{
		saved_tick_count = interfaces::globals->tick_count;
	}

}

void misc::movement(c_usercmd* cmd, int unFlags, int preFlags) {
	if (!csgo::local_player->is_alive())
		return;

	if (config::get().jumpbug)
	{
		if (utilities::get_key(config::get().jumpbug_key, config::get().jumpbug_key_s)) {
			if (!(unFlags & (1 << 0)) && preFlags & (1 << 0))
				cmd->buttons |= in_duck;

			if (preFlags & fl_onground)
				cmd->buttons &= ~in_jump;
		}
	}
	if (config::get().minijump && utilities::get_key(config::get().minijump_key, config::get().minijump_key_s) && unFlags & (1 << 0) && !(preFlags & (1 << 0))) {
		cmd->buttons &= ~in_forward;
		interfaces::engine->execute_cmd("-forward");
		cmd->buttons |= in_jump;
		cmd->buttons |= in_duck;
	}
	if (config::get().edgejump && utilities::get_key(config::get().edgejump_key, config::get().edgejump_key_s) && unFlags & (1 << 0) && !(preFlags & (1 << 0))) {
		cmd->buttons &= ~in_forward;
		interfaces::engine->execute_cmd("-forward");
		cmd->buttons |= in_jump;
	}
	if (config::get().ljbind && utilities::get_key(config::get().ljbind_key, config::get().ljbind_key_s) && unFlags & (1 << 0) && !(preFlags & (1 << 0))) {
		cmd->buttons &= ~in_forward;
		interfaces::engine->execute_cmd("-forward");
		cmd->buttons |= in_jump;
	}
}

void misc::autoduck(c_usercmd* cmd) {
	static int saved_tick;

	int duck_pre_flags = csgo::local_player->flags();
	int duck_post_flags;
	if (config::get().autoduck && utilities::get_key(config::get().autoduck_key, config::get().autoduck_key_s))
		for (size_t i = 0; i < 10; i++)
		{
			int buttons = cmd->buttons;
			cmd->buttons |= in_duck;
			prediction::start(cmd);
			prediction::end();
			duck_post_flags = csgo::local_player->flags();
			cmd->buttons = buttons;
		}
	if (config::get().autoduck && utilities::get_key(config::get().autoduck_key, config::get().autoduck_key_s) && duck_post_flags & (1 << 0) && !(duck_pre_flags & (1 << 0))) {
		saved_tick = interfaces::globals->tick_count;
		cmd->buttons |= in_duck;
	}
	if (interfaces::globals->tick_count - saved_tick > 0 && interfaces::globals->tick_count - saved_tick < 15)
		cmd->buttons |= in_duck;
}

bool get_once = false;
void misc::clantag() {
	static auto time = 0.f;

	auto nci = interfaces::engine->get_net_channel_info();

	auto ticks = time_to_ticks(nci->get_average_latency(FLOW_OUTGOING)) + (float)interfaces::globals->tick_count;
	auto intervals = 0.33f / interfaces::globals->interval_per_tick;
	auto main_time = (int)(ticks / intervals) % (config::get().clantag == 1 ? 8 : 17);

	if (main_time != time)
	{
		if (config::get().clantag == 1) {
			switch (main_time)
			{
			case 1:
				utilities::apply_clan_tag("$");
				break;
			case 2:
				utilities::apply_clan_tag("o");
				break;
			case 3:
				utilities::apply_clan_tag("d");
				break;
			case 4:
				utilities::apply_clan_tag("i");
				break;
			case 5:
				utilities::apply_clan_tag("o");
				break;
			case 6:
				utilities::apply_clan_tag("$");
				break;
			case 7:
				utilities::apply_clan_tag("");
				break;
			}
		}
		else if (config::get().clantag == 2)
		{
			switch (main_time)
			{
			case 1:
				utilities::apply_clan_tag("f");
				break;
			case 2:
				utilities::apply_clan_tag("fa");
				break;
			case 3:
				utilities::apply_clan_tag("fad");
				break;
			case 4:
				utilities::apply_clan_tag("fade");
				break;
			case 5:
				utilities::apply_clan_tag("faded");
				break;
			case 6:
				utilities::apply_clan_tag("faded ");
				break;
			case 7:
				utilities::apply_clan_tag("faded t");
				break;
			case 8:
				utilities::apply_clan_tag("faded th");
				break;
			case 9:
				utilities::apply_clan_tag("faded tha");
				break;
			case 10:
				utilities::apply_clan_tag("faded than");
				break;
			case 11:
				utilities::apply_clan_tag("faded than ");
				break;
			case 12:
				utilities::apply_clan_tag("faded than a");
				break;
			case 13:
				utilities::apply_clan_tag("faded than a ");
				break;
			case 14:
				utilities::apply_clan_tag("faded than a h");
				break;
			case 15:
				utilities::apply_clan_tag("faded than a ho");
				break;
			case 16:
				utilities::apply_clan_tag("faded than a hoe");
				break;
			}
		}
		else //We end up here if its not 1 or 2
			utilities::apply_clan_tag("");
	}

	time = main_time;
}

int fps() {
	static int iFps, iLastFps;
	static float flLastTickCount, flTickCount;
	flTickCount = clock() * 0.001f;
	iFps++;
	if ((flTickCount - flLastTickCount) >= 1.0f) {
		flLastTickCount = flTickCount;
		iLastFps = iFps;
		iFps = 0;
	}
	return iLastFps;
}

/*int tickrate() {
	if (!interfaces::engine->is_connected() || !interfaces::engine->is_in_game())
	{
		int tickrate = interfaces::globals->tick_count();
		return tickrate;
	}
} */

static vec3_t ebpos = { 0,0,0 };
void misc::watermark() {
	if (config::get().watermark) {
		time_t now = time(0);
		tm* local_tm = localtime(&now);

		std::vector<std::string> time = {
			std::to_string(local_tm->tm_hour),
			std::to_string(local_tm->tm_min),
			std::to_string(local_tm->tm_sec)
		};

		for (auto& elem : time)
		{
			if (elem.length() < 2)
				elem = "0" + elem;
		}

		std::string format = config::get().watermark_format;

		/*
		* %b - build
		* %h - hour
		* %m - minute
		* %s - second
		* %f - fps
		* %S - spotify
		* %t - tick
		*/

		bool is_clean = false;
		std::size_t pos;
		while (!is_clean) {
			is_clean = true;

			pos = format.find("%b", 0);
			if (pos != std::string::npos) {
				is_clean = false;

				format.replace(pos, 2, "Dev");

				continue;
			}

			pos = format.find("%h", 0);
			if (pos != std::string::npos) {
				is_clean = false;

				format.replace(pos, 2, time[0]);

				continue;
			}

			pos = format.find("%m", 0);
			if (pos != std::string::npos) {
				is_clean = false;

				format.replace(pos, 2, time[1]);

				continue;
			}

			pos = format.find("%s", 0);
			if (pos != std::string::npos) {
				is_clean = false;

				format.replace(pos, 2, time[2]);

				continue;
			}

			pos = format.find("%f", 0);
			if (pos != std::string::npos) {
				is_clean = false;

				format.replace(pos, 2, std::to_string(fps()));

				continue;
			}

			pos = format.find("%S", 0);
			if (pos != std::string::npos) {
				is_clean = false;

				data::spotifytitle;
				format.replace(pos, 2, data::spotifytitle);

				continue;
			}

            pos = format.find("%t", 0);
			if (pos != std::string::npos) {
				is_clean = false;

//				format.replace(pos, 2, std::to_string(tickrate()));

				continue;
			}
		}

		int x, y, w;
		interfaces::engine->get_screen_size(x, y);

		// need text width to position text correctly
		w = draw_list->get_text_width(format.c_str(), draw_list->fonts.tahoma);
		
		// draw watermark in top left corner
		draw_list->text(
			x - w - 5,
			5,
			draw_list->fonts.tahoma,
			format.c_str(),
			color(255, 255, 255, 255),
			false,
			1,
			color(0, 0, 0, 255)
		);

		data::wtrmusicspecoff += 15;
	}

	if (config::get().watermark_alt) {

		std::vector<std::string> choices = {
			"INTERIUM CS:GO",
			"ODIO CS:GO",
			"INTERWEBZ CS:GO"
		};

		int x, y;
		interfaces::engine->get_screen_size(x, y);

		x = 250;
		y = 20;

		// draw iwebz watermark text
		draw_list->text(
	  /*x*/	config::get().watermark_alt_x + config::get().watermark_alt_w * 0.5,
	  /*y*/	config::get().watermark_alt_y + 2,
   /*font*/	draw_list->fonts.calibri,
   /*text*/	choices[config::get().watermark_alt_type],
  /*color*/	color(255, 255, 255),
 /*center*/	false,
/*shdwtyp*/	2,
/*shdwclr*/	color(0, 0, 0)
		);
	}

	return;
}

bool surf_check(vec3_t pos) {
	vec3_t vecMin = csgo::local_player->collideable()->mins();
	vec3_t vecMax = csgo::local_player->collideable()->maxs();

	std::array<vec3_t, 4U> arrPoints =
	{
		vec3_t(vecMin.x, vecMin.y, vecMin.z),
		vec3_t(vecMin.x, vecMax.y, vecMin.z),
		vec3_t(vecMax.x, vecMax.y, vecMin.z),
		vec3_t(vecMax.x, vecMin.y, vecMin.z)
	};

	if (arrPoints.data() == nullptr)
		return false;

	//1
	trace_t trace1;
	ray_t ray1;
	ray1.initialize(pos + arrPoints[0], pos + arrPoints[0]);
	trace_filter_skip_one_entity filter1(csgo::local_player);
	interfaces::trace_ray->trace_ray(ray1, MASK_PLAYERSOLID, &filter1, &trace1);
	
	//2
	trace_t trace2;
	ray_t ray2;
	ray2.initialize( pos + arrPoints[1], pos + arrPoints[1]);
	trace_filter_skip_one_entity filter2(csgo::local_player);
	interfaces::trace_ray->trace_ray(ray2, MASK_PLAYERSOLID, &filter2, &trace2);

	//3
	trace_t trace3;
	ray_t ray3;
	ray3.initialize( pos + arrPoints[2], pos + arrPoints[2]);
	trace_filter_skip_one_entity filter3(csgo::local_player);
	interfaces::trace_ray->trace_ray(ray3, MASK_PLAYERSOLID, &filter3, &trace3);
	
	//4
	trace_t trace4;
	ray_t ray4;
	ray4.initialize(pos + arrPoints[3], pos + arrPoints[3]);
	trace_filter_skip_one_entity filter4(csgo::local_player);
	interfaces::trace_ray->trace_ray(ray4, MASK_PLAYERSOLID, &filter4, &trace4);
	
	float sv_standable = 0.7f; /*interfaces::console->get_convar("sv_standable_normal")->float_value;*/
	if (trace1.plane.normal.z + trace2.plane.normal.z + trace3.plane.normal.z + trace4.plane.normal.z > 0.f)
		interfaces::chat->chatprintf(0, 0, "plane1: %f, plane2: %f, plane3: %f, plane4: %f, sv_standable: %f ", trace1.plane.normal.z, trace2.plane.normal.z, trace3.plane.normal.z, trace4.plane.normal.z, sv_standable);

	return (trace1.plane.normal.z > 0.f || trace2.plane.normal.z > 0.f || trace3.plane.normal.z > 0.f || trace4.plane.normal.z > 0.f) && (trace1.plane.normal.z >= sv_standable || trace2.plane.normal.z >= sv_standable || trace3.plane.normal.z >= sv_standable || trace4.plane.normal.z >= sv_standable);
}

void misc::draw_traces() {

}

static bool crouched = false;

int savedbuttons;

void misc::edgebug_stage1(c_usercmd* cmd)
{
	if (globalStore::inEB)
		data::will_edgebug_amount = 1;
	else
		data::will_edgebug_amount = 0;

	if (!csgo::local_player || !csgo::local_player->is_alive())
	{
		globalStore::inEB = false;
		globalStore::lastEB = 0;
		return;
	}

	if (!config::get().edgebug || !utilities::get_key(config::get().edgebug_key, config::get().edgebug_key_s))
	{
		globalStore::inEB = false;
		globalStore::lastEB = 0;
		return;
	}

	if (prediction::flags & 1 || csgo::local_player->move_type() == movetype_ladder || csgo::local_player->move_type() == movetype_observer || csgo::local_player->move_type() == movetype_noclip)
	{
		globalStore::inEB = false;
		globalStore::lastEB = 0;
		return;
	}

	if (globalStore::inEB)
	{
		if (crouched)
			cmd->buttons |= in_duck;

		else
			cmd->buttons &= ~in_duck;

		cmd->forwardmove = 0.f;
		cmd->sidemove = 0.f;
		cmd->buttons = cmd->buttons & ~(in_forward | in_back | in_moveright | in_moveleft);

		if (globalStore::lastEB < interfaces::globals->tick_count)
		{
			globalStore::inEB = false;
			return;
		}
	}


	vec3_t originalpos = prediction::origin;
	vec3_t originalvel = prediction::velocity;
	int originalflags = prediction::flags;

	if (!globalStore::inEB)
	{
		for (int predRound = 0; predRound < 2; predRound++)
		{
			if (globalStore::inEB)
				break;

			// this loop Right Here is So Incredibly scuffed i am ashamed of it with all my soul and heart
			for (int i = -1; i < 150; i++)
			{
				prediction::restoreentitytopredictedframe(i);

				if (csgo::local_player->origin().distance_to(originalpos) == 0.f && csgo::local_player->velocity().distance_to(originalvel) == 0.f && originalflags == csgo::local_player->flags())
				{
					break;
				}
			}
			savedbuttons = cmd->buttons;
			if (predRound == 0)
			{
				crouched = false;
				cmd->buttons &= ~in_duck;
			}
			else
			{
				crouched = true;
				cmd->buttons |= in_duck;
			}

			for (int ticksPredicted = 0; ticksPredicted < config::get().eb_ticks; ticksPredicted++)
			{
				vec3_t old_velocity = csgo::local_player->velocity();
				int old_flags = csgo::local_player->flags();
				vec3_t old_pos = csgo::local_player->origin();
				prediction::start(cmd);
				prediction::end();
				vec3_t predicted_velocity = csgo::local_player->velocity();
				int predicted_flags = csgo::local_player->flags();
				if (old_velocity.z > 0.f || old_flags & 1 || round(predicted_velocity.length_2d()) == 0.f || round(old_velocity.length_2d()) == 0.f || csgo::local_player->move_type() == movetype_ladder)
				{
					globalStore::inEB = false;
					break;
				}

				if (floor(predicted_velocity.z) == -7.f && !(predicted_flags & 1) && floor(old_velocity.z) < -7.f)
				{
					globalStore::inEB = true;
					globalStore::lastEB = interfaces::globals->tick_count + (ticksPredicted + 1);
				}

				if (globalStore::inEB == false)
				{
					if (floor(predicted_velocity.z) > floor(old_velocity.z) && !(predicted_flags & 1) && old_velocity.z < 0.f && predicted_velocity.z < 0.f) {

						globalStore::inEB = true;
						
						globalStore::lastEB = interfaces::globals->tick_count + (ticksPredicted + 1);

					}
				}


				if (globalStore::inEB == false)
				{
					if (round(predicted_velocity.z) == round(old_velocity.z - predicted_velocity.z * interfaces::globals->interval_per_tick) && old_velocity.z < -6.f && predicted_velocity.z < -6.f && predicted_velocity.z > old_velocity.z)
					{
						globalStore::inEB = true;
						globalStore::lastEB = interfaces::globals->tick_count + (ticksPredicted + 1);
					}
				}

				if (globalStore::inEB)
				{
					ebpos = old_pos;
					break;
				}

			}
			cmd->buttons = savedbuttons;
		}
	}
}

void misc::keystrokes() {
	if (!config::get().keystrokes || !csgo::local_player->is_alive())
		return;

	color keystrokes_clr = color(config::get().keystrokes_clr[0] * 255, config::get().keystrokes_clr[1] * 255, config::get().keystrokes_clr[2] * 255, config::get().keystrokes_clr[3] * 255);
	color keystrokes_p_clr = color(config::get().keystrokes_p_clr[0] * 255, config::get().keystrokes_p_clr[1] * 255, config::get().keystrokes_p_clr[2] * 255, config::get().keystrokes_p_clr[3] * 255);

	c_usercmd* cmd = data::get_cmd;
	int x, y;
	interfaces::engine->get_screen_size(x, y);
	int off = draw_list->get_text_width("W", draw_list->fonts.indicator_font);
	draw_list->text(x / 2, y - config::get().keystrokes_offset, draw_list->fonts.indicator_font, "W", cmd->buttons & in_forward ? keystrokes_p_clr : keystrokes_clr, true, 0, color(0, 0, 0, 0));
	draw_list->text(x / 2 - off, y - config::get().keystrokes_offset + off, draw_list->fonts.indicator_font, "A", cmd->buttons & in_moveleft ? keystrokes_p_clr : keystrokes_clr, true, 0, color(0, 0, 0, 0));
	draw_list->text(x / 2, y - config::get().keystrokes_offset + off, draw_list->fonts.indicator_font, "S", cmd->buttons & in_back ? keystrokes_p_clr : keystrokes_clr, true, 0, color(0, 0, 0, 0));
	draw_list->text(x / 2 + off, y - config::get().keystrokes_offset + off, draw_list->fonts.indicator_font, "D", cmd->buttons & in_moveright ? keystrokes_p_clr : keystrokes_clr, true, 0, color(0, 0, 0, 0));

	if (config::get().keystrokes_cj) {
		draw_list->text(x / 2 - off, y - config::get().keystrokes_offset, draw_list->fonts.indicator_font, "C", cmd->buttons & in_duck ? keystrokes_p_clr : keystrokes_clr, true, 0, color(0, 0, 0, 0));
		draw_list->text(x / 2 + off, y - config::get().keystrokes_offset, draw_list->fonts.indicator_font, "J", cmd->buttons & in_jump ? keystrokes_p_clr : keystrokes_clr, true, 0, color(0, 0, 0, 0));
	}
}

const char* hitgroup_name(int hitgroup) {
	switch (hitgroup) {
	case hitgroup_head:
		return "Head";
	case hitgroup_leftleg:
		return "Left Leg";
	case hitgroup_rightleg:
		return "Right Leg ";
	case hitgroup_stomach:
		return "Stomach";
	case hitgroup_leftarm:
		return "Left Arm";
	case hitgroup_rightarm:
		return "Right Arm";
	default:
		return "Body";
	}
}

std::deque<std::pair<vec3_t, vec3_t>> checkpoints;

int currentcheckpoint{ 0 };
float pressdelay{ 0.f };


// pasted straight from reflect.codes, still retarded to make it work LMAO
void misc::CheckpointCMOVE(c_usercmd* cmd)
{
	if (!csgo::local_player || !interfaces::engine->is_connected() || !interfaces::engine->is_in_game() || !config::get().checkpoint)
	{
		checkpoints.clear();
		currentcheckpoint = 0;
		pressdelay = 0;
		return;
	}

	if (csgo::local_player->is_alive() && pressdelay < interfaces::globals->realtime)
	{

		if (!config::get().checkpoint || !utilities::get_key(config::get().checkpoint_key, config::get().checkpoint_key_s))
		{
			checkpoints.push_front({ vec3_t(cmd->viewangles.x, cmd->viewangles.y, 0.f), prediction::origin });
			currentcheckpoint = 0;
			if (checkpoints.size() > 99)
				checkpoints.pop_back();
			pressdelay = interfaces::globals->realtime + 0.2;
		}

		if (!checkpoints.empty())
		{
			if (!config::get().checkpoint || !utilities::get_key(config::get().teleport_key, config::get().teleport_key_s))
			{

				auto& cur = checkpoints.at(currentcheckpoint);
				std::string cmd = crypt_str("setpos ") + std::to_string(cur.second.x) + crypt_str(" ") + std::to_string(cur.second.y) + crypt_str(" ") + std::to_string(cur.second.z) + crypt_str(";");
				interfaces::engine->execute_cmd(cmd.c_str());
				cmd = crypt_str("setang ") + std::to_string(cur.first.x) + crypt_str(" ") + std::to_string(cur.first.y) + crypt_str(" ") + std::to_string(cur.first.z) + crypt_str(";");
				interfaces::engine->execute_cmd(cmd.c_str());
				pressdelay = interfaces::globals->realtime + 0.2;
			}

			if (!config::get().checkpoint || !utilities::get_key(config::get().teleport_nextkey, config::get().teleport_nextkey_s))
			{
				if (currentcheckpoint > 0)
					currentcheckpoint--;
				pressdelay = interfaces::globals->realtime + 0.2;
			}

			if (!config::get().checkpoint || !utilities::get_key(config::get().teleport_prevkey, config::get().teleport_prevkey_s))
			{
				if (currentcheckpoint + 1 < checkpoints.size())
					currentcheckpoint++;
				pressdelay = interfaces::globals->realtime + 0.2;
			}

			if (!config::get().checkpoint || !utilities::get_key(config::get().teleport_undokey, config::get().teleport_undokey_s))
			{
				checkpoints.erase(checkpoints.begin() + currentcheckpoint);
				if (currentcheckpoint >= checkpoints.size())
					currentcheckpoint = max(0, checkpoints.size() - 1);
				pressdelay = interfaces::globals->realtime + 0.2;
			}
		}
	}
}

void misc::hit_info(i_game_event* event) {

	if (!config::get().hit_info)
		return;

	if (!event)
		return;

	auto local_player = reinterpret_cast<player_t*>(interfaces::entity_list->get_client_entity(interfaces::engine->get_local_player()));
	if (!local_player)
		return;

	auto victim = interfaces::engine->get_player_for_user_id(event->get_int("userid"));
	if (!victim)
		return;

	auto attacker = interfaces::entity_list->get_client_entity(interfaces::engine->get_player_for_user_id(event->get_int("attacker")));
	if (!attacker)
		return;

	if (attacker == local_player) {
		auto entity = reinterpret_cast<player_t*>(interfaces::entity_list->get_client_entity(victim));
		if (!entity) {
			return;
		}

		player_info_t info;
		interfaces::engine->get_player_info(entity->index(), &info);


		auto damage = event->get_int("dmg_health");
		if (!damage)
			return;

		auto health = event->get_int("health");
		if (!health && health != 0)
			return;

		auto hitbox = event->get_int("hitgroup");
		if (!hitbox) {
			std::string player_name = info.name;
			interfaces::chat->chatprintf(0, 0, " \x0COdio \x08| Hit \x0C%s\x08 for \x0C%d\x08 damage (\x0C%d\x08 remaining). \n", player_name.c_str(), damage, health);
			return;
		}

		auto hitgroup = hitgroup_name(hitbox);

		std::string player_name = info.name;

		interfaces::chat->chatprintf(0,0," \x0COdio \x08| Hit \x0C%s \x08in the \x0C%s\x08 for \x0C%d\x08 damage (\x0C%d\x08 remaining). \n", player_name.c_str(), hitgroup, damage, health);
	}
}

float hitmarker_alpha;

void misc::hit_sound(i_game_event* event) {
	if (!config::get().hit_sound && !config::get().hit_marker)
		return;

	if (!csgo::local_player)
		return;

	if (!event)
		return;

	auto local_player = reinterpret_cast<player_t*>(interfaces::entity_list->get_client_entity(interfaces::engine->get_local_player()));
	if (!local_player)
		return;

	auto attacker = interfaces::entity_list->get_client_entity(interfaces::engine->get_player_for_user_id(event->get_int("attacker")));
	if (!attacker)
		return;

	if (attacker == local_player) {
		hitmarker_alpha = 255; 
		if (config::get().hit_sound)
		{
			switch (config::get().hit_sound_style) {
			case 0:
				interfaces::surface->play_sound("buttons\\arena_switch_press_02.wav");
				break;
			case 1:
				interfaces::surface->play_sound("survival\\money_collect_04.wav");
				break;
			case 2:
				interfaces::surface->play_sound("ui\\beep07.wav");
				break;
			}
		}
	}
}

void misc::hit_marker() {
	if (!config::get().hit_marker)
		return;

	if (!csgo::local_player)
		return;

	int width, height;
	interfaces::engine->get_screen_size(width, height);
	int width_mid = width / 2;
	int height_mid = height / 2;

	if (hitmarker_alpha > 0) {
		float alpha = hitmarker_alpha;

		draw_list->line_init(width_mid + 6, height_mid + 6, width_mid + 3, height_mid + 3, color(config::get().hit_marker_clr[0] * 255, config::get().hit_marker_clr[1] * 255, config::get().hit_marker_clr[2] * 255, alpha));
		draw_list->line_init(width_mid - 6, height_mid + 6, width_mid - 3, height_mid + 3, color(config::get().hit_marker_clr[0] * 255, config::get().hit_marker_clr[1] * 255, config::get().hit_marker_clr[2] * 255, alpha));
		draw_list->line_init(width_mid + 6, height_mid - 6, width_mid + 3, height_mid - 3, color(config::get().hit_marker_clr[0] * 255, config::get().hit_marker_clr[1] * 255, config::get().hit_marker_clr[2] * 255, alpha));
		draw_list->line_init(width_mid - 6, height_mid - 6, width_mid - 3, height_mid - 3, color(config::get().hit_marker_clr[0] * 255, config::get().hit_marker_clr[1] * 255, config::get().hit_marker_clr[2] * 255, alpha));

		hitmarker_alpha -= interfaces::globals->frame_time * 255;
	}
}


void misc::indicators() {
	if (!csgo::local_player)
		return;

	if (config::get().indicators)
	{
		int x, y, count = 0;
		interfaces::engine->get_screen_size(x, y);
		std::string indicator_string;
		if (config::get().pixelsurf && utilities::get_key(config::get().pixelsurf_key, config::get().pixelsurf_key_s))
		{
			count++;
			indicator_string.append("ps");
		}
		if (config::get().jumpbug && utilities::get_key(config::get().jumpbug_key, config::get().jumpbug_key_s))
		{
			count++;
			if (count > 1)
				indicator_string.append(" ");
			indicator_string.append("jb");
		}
		if (config::get().edgebug && utilities::get_key(config::get().edgebug_key, config::get().edgebug_key_s))
		{
			count++;
			if (count > 1)
				indicator_string.append(" ");
			indicator_string.append("eb");
		}
		if (config::get().edgejump && utilities::get_key(config::get().edgejump_key, config::get().edgejump_key_s))
		{
			count++;
			if (count > 1)
				indicator_string.append(" ");
			indicator_string.append("ej");
		}
		if (config::get().ljbind && utilities::get_key(config::get().ljbind_key, config::get().ljbind_key_s))
		{
			count++;
			if (count > 1)
				indicator_string.append(" ");
			indicator_string.append("lj");
		}
		if (config::get().minijump && utilities::get_key(config::get().minijump_key, config::get().minijump_key_s))
		{
			count++;
			if (count > 1)
				indicator_string.append(" ");
			indicator_string.append("mj");
		}
		if (config::get().ladderjump && utilities::get_key(config::get().ladderjump_key, config::get().ladderjump_key_s))
		{
			count++;
			if (count > 1)
				indicator_string.append(" ");
			indicator_string.append("laj");
		}
		if (config::get().autoduck && utilities::get_key(config::get().autoduck_key, config::get().autoduck_key_s))
		{
			count++;
			if (count > 1)
				indicator_string.append(" ");
			indicator_string.append("ad");
		}
		if (config::get().ladder_glide && utilities::get_key(config::get().ladder_glide_key, config::get().ladder_glide_key_s))
		{
			count++;
			if (count > 1)
				indicator_string.append(" ");
			indicator_string.append("lg");
		}
		if (config::get().headbounce && utilities::get_key(config::get().headbounce_key, config::get().headbounce_key_s))
		{
			count++;
			if (count > 1)
				indicator_string.append(" ");
			indicator_string.append("ahb");
		}

		if (config::get().indicators_caps) {
			std::transform(indicator_string.begin(), indicator_string.end(), indicator_string.begin(),
				[](unsigned char c) { return std::toupper(c); });
		}

		color indicators_clr = color(config::get().indicators_clr[0] * 255, config::get().indicators_clr[1] * 255, config::get().indicators_clr[2] * 255, config::get().indicators_clr[3] * 255);
		draw_list->text(x / 2, y - config::get().indicators_offset, draw_list->fonts.indicator_font, indicator_string, indicators_clr, true);
	}
}
/*
void Misc::voterevealer(GameEvent& event) noexcept {
	if (!config->misc.voteRevealer)
		return;
	int vote = event.getInt("vote_option");
	int id = event.getInt("entityid");
	PlayerInfo player;
	if (interfaces->engine->getPlayerInfo(interfaces->engine->getPlayerForUserID(id), player)) {
		std::string cmd;
		if (config->misc.voteTeamOnly) {
			cmd += "say_team "";
		}
		else {
			cmd += "say "";
		}
		cmd += player.name;
		if (vote == 0) {
			cmd += " voted yes";
		}
		else {
			cmd += " voted no";
		}
		cmd += '"';
		interfaces->engine->clientCmdUnrestricted(cmd.c_str());
	}
}*/

void misc::grenade_trail() {
	static auto nade{ interfaces::console->get_convar("cl_grenadepreview") };
	nade->callbacks.size = 0;
	nade->set_value(config::get().nadepred);
}

void misc::rankreveal(c_usercmd* cmd) {
	if (!config::get().rankreveal)
		return;

	if (cmd->buttons & in_score)
		interfaces::client->dispatch_user_message(cs_um_serverrankrevealall, 0, 0, nullptr);
}

void misc::blockbot(c_usercmd* cmd) {
	if (!config::get().blockbot || !utilities::get_key(config::get().blockbot_key, config::get().blockbot_key_s))
		return;

	float m_best_distance = 250.0f;
	int m_index = -1;

	for (auto i = 1; i < interfaces::globals->max_clients; i++) {
		auto entity = (player_t*)interfaces::entity_list->get_client_entity(i);
		if (!entity || entity->dormant() || !entity->is_alive() || entity == csgo::local_player) continue;

		float m_distance = csgo::local_player->abs_origin().distance_to(entity->abs_origin());
		if (m_distance < m_best_distance) {
			m_best_distance = m_distance;
			m_index = i;
		}
	}

	auto entity = (player_t*)interfaces::entity_list->get_client_entity(m_index);
	if (!entity) return;

	float m_speed = 450.0f;

	vec3_t local_angles;
	interfaces::engine->get_view_angles(local_angles);

	vec3_t m_forward = entity->abs_origin() - csgo::local_player->abs_origin();
	if (entity->get_hitbox_position(hitbox_head).z < csgo::local_player->abs_origin().z && csgo::local_player->abs_origin().distance_to(entity->abs_origin()) < 100.0f) {
		cmd->forwardmove = ((sin(DEG2RAD(local_angles.y)) * m_forward.y) + (cos(DEG2RAD(local_angles.y)) * m_forward.x)) * m_speed;
		cmd->sidemove = ((cos(DEG2RAD(local_angles.y)) * -m_forward.y) + (sin(DEG2RAD(local_angles.y)) * m_forward.x)) * m_speed;
	}
	else {
		auto yaw_delta = (atan2(m_forward.y, m_forward.x) * 180.0f / M_PI) - local_angles.y;
		if (yaw_delta > 180) { yaw_delta -= 360; }
		else if (yaw_delta < -180) { yaw_delta += 360; }
		if (yaw_delta > 0.25) { cmd->sidemove = -m_speed; }
		else if (yaw_delta < -0.25) { cmd->sidemove = m_speed; }
	}
}

void misc::ladder_jump(c_usercmd* cmd) {
	static int saved_tick;

	if (!csgo::local_player || !csgo::local_player->is_alive()) {
		return;
	}

	if (config::get().ladderjump && utilities::get_key(config::get().ladderjump_key, config::get().ladderjump_key_s)) {
		const int pre = csgo::local_player->move_type();

		prediction::start(cmd);
		prediction::end();

		const int post = csgo::local_player->move_type(); 
		if (pre == movetype_ladder)
		{
			if (post != movetype_ladder)
			{
				saved_tick = interfaces::globals->tick_count;
				cmd->buttons |= in_jump;
				cmd->forwardmove = 0.f;
				cmd->sidemove = 0.f;
				cmd->buttons = cmd->buttons & ~(in_forward | in_back | in_moveright | in_moveleft);
			}
		}

		if (interfaces::globals->tick_count - saved_tick > 1 && interfaces::globals->tick_count - saved_tick < 15)
		{
			cmd->forwardmove = 0.f;
			cmd->sidemove = 0.f;
			cmd->buttons = cmd->buttons & ~(in_forward | in_back | in_moveright | in_moveleft);
			cmd->buttons |= in_duck;
		}
	}
}

void misc::vote_revealer(i_game_event* event) {
	if (!config::get().vote_revealer)
		return;

	int vote = event->get_int("vote_option");
	int id = event->get_int("entityid");
	player_info_t player;
	interfaces::engine->get_player_info(id, &player);
	interfaces::chat->chatprintf(0, 0, " \x0COdio \x08| \x0C%s\x08 voted %s\x08.\n", player.name, vote == 0 ? "\x04YES" : "\x02NO");
}

void misc::ladder_glide(c_usercmd* cmd) {
	const int move_type = csgo::local_player->move_type();

	if (move_type == movetype_ladder)
	{
		//cmd->buttons |= in_jump;
		//cmd->buttons |= in_moveleft;
	}
}

void misc::skyremoval() {
	static auto* skyremoval = interfaces::console->get_convar("r_3dsky");
	if (config::get().skyremoval)
	{
		skyremoval->set_value(0);
	}
	else
	{
		skyremoval->set_value(1);
	}
}

void misc::postprocessremoval() {
	static auto* postprocessremoval = interfaces::console->get_convar("mat_postprocess_enable");
	if (config::get().postprocessremoval)
	{
		postprocessremoval->set_value(0);
	}
	else
	{
		postprocessremoval->set_value(1);
	}
}

void misc::bloomremoval() {
	static auto* bloomremoval = interfaces::console->get_convar("mat_disable_bloom");
	if (config::get().bloomremoval)
	{
		bloomremoval->set_value(0);
	}
	else
	{
		bloomremoval->set_value(1);
	}
}

void misc::shadowremoval() {
	static auto* shadowremoval = interfaces::console->get_convar("cl_csm_enabled");
	if (config::get().shadowremoval)
	{
		shadowremoval->set_value(0);
	}
	else
	{
		shadowremoval->set_value(1);
	}
}

void misc::swayscaleremoval() {
	static auto* swayscale = interfaces::console->get_convar("cl_wpn_sway_scale");
	if (config::get().swayscaleremoval)
	{
		swayscale->set_value(0);
	}
	else
	{
		swayscale->set_value(1);
	}
}
