#include "../features.hpp"
#include "../../config/config.h"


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

	if (config::get().rainbow_velocity)
	velo_clr = color(fromhsvtor(velocity * 0.0016f, 1.f, 1.f), fromhsvtog(velocity * 0.0016f, 1.f, 1.f), fromhsvtob(velocity * 0.0016f, 1.f, 1.f), 255);

	//Only Velocity
	if (config::get().ind_style == 0)
		draw_list->text(x / 2, y - config::get().velocityind_offset, draw_list->fonts.indicator_font, std::to_string(velocity) , velo_clr, true);
	//show pre for time
	else if (config::get().ind_style == 1)
		draw_list->text(x / 2, y - config::get().velocityind_offset, draw_list->fonts.indicator_font, saved_tick2 + 150 > interfaces::globals->tick_count ? std::to_string(velocity) + " (" + std::to_string(savedvelocity) + ")" : std::to_string(velocity), velo_clr, true);
	else
	//alaways show pre
		draw_list->text(x / 2, y - config::get().velocityind_offset, draw_list->fonts.indicator_font, std::to_string(velocity) + " (" + std::to_string(savedvelocity) + ")", velo_clr, true);

	if (saved_tick + 5 < interfaces::globals->tick_count)
	{
		if (!config::get().rainbow_velocity)
		lastvelocity == velocity ? velo_clr = color(config::get().even_velo_clr[0] * 255, config::get().even_velo_clr[1] * 255, config::get().even_velo_clr[2] * 255, config::get().even_velo_clr[3] * 255) : lastvelocity < velocity ? velo_clr = color(config::get().plus_velo_clr[0] * 255, config::get().plus_velo_clr[1] * 255, config::get().plus_velo_clr[2] * 255, config::get().plus_velo_clr[3] * 255) : velo_clr = color(config::get().minus_velo_clr[0] * 255, config::get().minus_velo_clr[1] * 255, config::get().minus_velo_clr[2] * 255, config::get().minus_velo_clr[3] * 255);

		lastvelocity = velocity;
		saved_tick = interfaces::globals->tick_count;
	}
}

void misc::stamina_indicator() {
	if (!interfaces::engine->is_connected() || !interfaces::engine->is_in_game() || !csgo::local_player->is_alive() || !csgo::local_player)
		return;

	static int saved_tick2 = 0;

	static bool lol;

	static std::string savedstamina;

	if (!config::get().staminaind)
		return;

	char buffer[64];
	sprintf_s(buffer, "%.1f", csgo::local_player->stamina());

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

	//Only stamina
	if (config::get().ind_style == 0)
		draw_list->text(x / 2, y - config::get().staminaind_offset, draw_list->fonts.indicator_font, stamina_, color(config::get().stamina_clr[0] * 255, config::get().stamina_clr[1] * 255, config::get().stamina_clr[2] * 255, config::get().stamina_clr[3] * 255), true);
	//show pre for time
	else if (config::get().ind_style == 1)
		draw_list->text(x / 2, y - config::get().staminaind_offset, draw_list->fonts.indicator_font, saved_tick2 + 150 > interfaces::globals->tick_count ? stamina_ + " (" + savedstamina + ")" : stamina_, color(config::get().stamina_clr[0] * 255, config::get().stamina_clr[1] * 255, config::get().stamina_clr[2] * 255, config::get().stamina_clr[3] * 255), true);
	else
		//alaways show pre
		draw_list->text(x / 2, y - config::get().staminaind_offset, draw_list->fonts.indicator_font, stamina_ + " (" + savedstamina + ")", color(config::get().stamina_clr[0] * 255, config::get().stamina_clr[1] * 255, config::get().stamina_clr[2] * 255, config::get().stamina_clr[3] * 255), true);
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

	if (!csgo::local_player || !csgo::local_player->is_alive() || !interfaces::engine->is_in_game()) 
		return;

	static int spectators = 0;
	static int text_width = 100;

	int x, y;
	interfaces::engine->get_screen_size(x, y);

	draw_list->rect_fill_init(8, y * 0.5 - 15, text_width, 15, color(0, 0, 0, 255));
	draw_list->text(8 + text_width * 0.5, y * 0.5 - 13, draw_list->fonts.second_font, "SPECTATORS", color(config::get().spectatorlist_clr[0] * 255, config::get().spectatorlist_clr[1] * 255, config::get().spectatorlist_clr[2] * 255, config::get().spectatorlist_clr[3] * 255) , true);
	draw_list->rect_fill_init(8, y * 0.5, text_width, spectators * 15, color(0, 0, 0, 255));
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

		if (draw_list->get_text_width(spectate_buffer, draw_list->fonts.second_font) > text_width)
			text_width = draw_list->get_text_width(spectate_buffer, draw_list->fonts.second_font) + 5;

		draw_list->text(11, y * 0.5 + (spectators * 15) + 1, draw_list->fonts.second_font, spectate_buffer, spectated_player == csgo::local_player ? color(config::get().spectatorlist_clr[0] * 255, config::get().spectatorlist_clr[1] * 255, config::get().spectatorlist_clr[2] * 255, config::get().spectatorlist_clr[3] * 255) : color(100, 100, 100, 255), false);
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
	static int random;

	if (move_type == movetype_ladder || move_type == movetype_noclip || move_type == movetype_observer)
		return;
 
	if (!(floor(unpredicted_velocity) >= -7 || floor(csgo::local_player->velocity().z) != -7 || (csgo::local_player->flags() & fl_onground)))
	{

		random = rand() % 17;
		data::edgebugged = true;
		data::edgebugs++;
		if (config::get().edgebugdetection) {

			if (config::get().edgebugeffect) {
				csgo::local_player->m_flHealthShotBoostExpirationTime() = interfaces::globals->cur_time + 1.f;
				interfaces::surface->play_sound("survival/money_collect_01.wav");
			}

			if (random == 0)
				interfaces::chat->chatprintf(0, 0, " \x01Tacohack\x01 |\x0A Edgebug \x01[\x01%i\x01]", data::edgebugs);
			else if (random == 1)
				interfaces::chat->chatprintf(0, 0, " \x02Tacohack\x01 |\x0A Edgebug \x01[\x02%i\x01]", data::edgebugs);
			else if (random == 2)
				interfaces::chat->chatprintf(0, 0, " \x03Tacohack\x01 |\x0A Edgebug \x01[\x03%i\x01]", data::edgebugs);
			else if (random == 3)
				interfaces::chat->chatprintf(0, 0, " \x04Tacohack \x01 |\x0A Edgebug \x01[\x04%i\x01]", data::edgebugs);
			else if (random == 4)
				interfaces::chat->chatprintf(0, 0, " \x05Tacohack\x01 |\x0A Edgebug \x01[\x05%i\x01]", data::edgebugs);
			else if (random == 5)
				interfaces::chat->chatprintf(0, 0, " \x06Tacohack\x01 |\x0A Edgebug \x01[\x06%i\x01]", data::edgebugs);
			else if (random == 6)
				interfaces::chat->chatprintf(0, 0, " \x07Tacohack	\x01 |\x0A Edgebug \x01[\x07%i\x01]", data::edgebugs);
			else if (random == 7)
				interfaces::chat->chatprintf(0, 0, " \x08Tacohack\x01 |\x0A Edgebug \x01[\x08%i\x01]", data::edgebugs);
			else if (random == 8)
				interfaces::chat->chatprintf(0, 0, " \x09Tacohack\x01 |\x0A Edgebug \x01[\x09%i\x01]", data::edgebugs);
			else if (random == 9)
				interfaces::chat->chatprintf(0, 0, " \x0ATacohack\x01 |\x0A Edgebug \x01[\x0A%i\x01]", data::edgebugs);
			else if (random == 10)
				interfaces::chat->chatprintf(0, 0, " \x0BTacohack\x01 |\x0A Edgebug \x01[\x0B%i\x01]", data::edgebugs);
			else if (random == 11)
				interfaces::chat->chatprintf(0, 0, " \x0CTacohack\x01 |\x0A Edgebug \x01[\x0C%i\x01]", data::edgebugs);
			else if (random == 12)
				interfaces::chat->chatprintf(0, 0, " \x0DTacohack\x01 |\x0A Edgebug \x01[\x0D%i\x01]", data::edgebugs);
			else if (random == 13)
				interfaces::chat->chatprintf(0, 0, " \x0ETacohack\x01 |\x0A Edgebug \x01[\x0E%i\x01]", data::edgebugs);
			else if (random == 14)
				interfaces::chat->chatprintf(0, 0, " \x0FTacohack\x01 |\x0A Edgebug \x01[\x0F%i\x01]", data::edgebugs);
			else
				interfaces::chat->chatprintf(0, 0, " \x10Tacohack\x01 |\x0A Edgebug \x01[\x10%i\x01]", data::edgebugs);

		}

	}
	else
		data::edgebugged = false;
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
/*
int savedbuttons;
void misc::edgebug_stage2(c_usercmd* cmd) {
	const int move_type = csgo::local_player->move_type();
	static int saved_tick;
	static int buttons;

	if (!interfaces::engine->is_connected() || !interfaces::engine->is_in_game() || !csgo::local_player->is_alive() || !csgo::local_player)
	{
		saved_tick = 0;
		return;
	}

	if (move_type == movetype_ladder || move_type == movetype_noclip || move_type == movetype_observer)
		return;

	if (data::edgebugged)
	{
		saved_tick = 0;
		data::will_edgebug_amount = 0;
		data::will_edgebug = false;
	}


	if (config::get().edgebug && utilities::get_key(config::get().edgebug_key, config::get().edgebug_key_s)) {

		if (data::will_edgebug)
		{
			saved_tick = interfaces::globals->tick_count;
		}

		if (interfaces::globals->tick_count - saved_tick <= data::edgebug_ticks_tostop)
		{
			if (data::will_edgebug_amount > 0)
			{ 
				cmd->sidemove = 0.0f;
				cmd->forwardmove = 0.0f;
				cmd->buttons = savedbuttons;
			}
			data::will_edgebug = false;
		}
		else {
			buttons = cmd->buttons;
			data::will_edgebug_amount = 0;
		}
	}
}

void misc::edgebug_stage1(c_usercmd* cmd) {
	const int move_type = csgo::local_player->move_type();
	static int buttons;
 
	if (!csgo::local_player->is_alive() || move_type == movetype_ladder || move_type == movetype_noclip || move_type == movetype_observer)
		return;

	if (config::get().edgebug && utilities::get_key(config::get().edgebug_key, config::get().edgebug_key_s) ) {
		for (int i = 1; i <= 32; i++)
		{
			float oldvelocity_z = csgo::local_player->velocity().z; 
			vec3_t al = csgo::local_player->velocity();
			int flags = csgo::local_player->flags();
			buttons = cmd->buttons; 
			if (tickrate_is_even) 
				cmd->buttons |= in_duck;
 

			prediction::start(cmd); 
			detecteb(cmd, csgo::local_player->velocity().z, al, csgo::local_player->velocity(), flags, csgo::local_player->flags());

			if (willhiteb && !data::will_edgebug && round(csgo::local_player->velocity().z) != 0.0 && !(csgo::local_player->flags() & fl_onground)) {
				savedbuttons = cmd->buttons; 
				data::will_edgebug = true;
				data::will_edgebug_amount++;
				data::edgebug_ticks_tostop = i;
				data::should_duck = i;
 
			}
			prediction::end();
			cmd->buttons = buttons; 
		}
	}
	else {
		data::will_edgebug = false;
		data::will_edgebug_amount = 0;
	}
}
*/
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
	static auto tickcount = interfaces::globals->tick_count;
	static bool resettag;
	static std::string a1, c2, o3, e4, a5, o6, a7;
	static int r1, r2, r3, r4, r5, r6, r7 = 1;
	if (!get_once)
	{
		//t
		a1 = r1 == 1 ? "\xD0\xB0" : "a";
		c2 = r2 == 1 ? "\xD1\x81" : "c";
		o3 = r3 == 1 ? "\xD0\xBE" : "o";

		e4 = r4 == 1 ? "\xD0\xB5" : "e";
		a5= r5 == 1 ? "\xD0\xB0" : "a";
		o6 = r6 == 1 ? "\xD0\xBE" : "o";
		a7 = r7 == 1 ? "\xD0\xB0" : "a";
		get_once = true;
	}
	if (abs(interfaces::globals->tick_count - tickcount) >= 10)
	{
		if (config::get().clantag)
		{
			/*static std::string clantag = "t" + a1 + c2 + o3 + ".int" + e4 + "rn" + a5 + "ti" + o6 + "n" + a7 + "l   ";

			std::rotate(clantag.begin(), clantag.begin() + 1, clantag.end());
			utilities::apply_clan_tag(clantag.c_str());*/
			switch (int(interfaces::globals->cur_time * 3) % 13)
			{
			case 1: utilities::apply_clan_tag(("t" + a1 + c2 + o3 + ".int" + e4 + "rn" + a5 + "ti").c_str()); break;
			case 2: utilities::apply_clan_tag(("t" + a1 + c2 + o3 + ".int" + e4 + "rn" + a5 + "ti").c_str()); break;
			case 3: utilities::apply_clan_tag(("t" + a1 + c2 + o3 + ".int" + e4 + "rn" + a5 + "ti").c_str()); break;
			case 4: utilities::apply_clan_tag((a1 + c2 + o3 + ".int" + e4 + "rn" + a5 + "ti" + o6).c_str()); break;
			case 5: utilities::apply_clan_tag((c2 + o3 + ".int" + e4 + "rn" + a5 + "ti"+ o6 +"n").c_str()); break;
			case 6:utilities::apply_clan_tag((o3 + ".int" + e4 + "rn" + a5 + "ti" + o6 + "n" + a7).c_str()); break;
			case 7:utilities::apply_clan_tag((".int" + e4 + "rn" + a5 + "ti" + o6 + "n" + a7 + "l").c_str()); break;
			case 8:utilities::apply_clan_tag((".int" + e4 + "rn" + a5 + "ti" + o6 + "n" + a7 + "l").c_str()); break;
			case 9:utilities::apply_clan_tag((".int" + e4 + "rn" + a5 + "ti" + o6 + "n" + a7 + "l").c_str()); break;
			case 10: utilities::apply_clan_tag((o3 + ".int" + e4 + "rn" + a5 + "ti" + o6 + "n" + a7).c_str()); break;
			case 11: utilities::apply_clan_tag((c2 + o3 + ".int" + e4 + "rn" + a5 + "ti" + o6 + "n").c_str()); break;
			case 12: utilities::apply_clan_tag((a1 + c2 + o3 + ".int" + e4 + "rn" + a5 + "ti" + o6).c_str()); break;
			case 13: utilities::apply_clan_tag(("t" + a1 + c2 + o3 + ".int" + e4 + "rn" + a5 + "ti").c_str()); resettag = true; break;
			}
		}
		else if (!config::get().clantag && resettag)
		{
			utilities::apply_clan_tag("");
			if (resettag)
				resettag = false;
		}

		tickcount = interfaces::globals->tick_count;
	}
}
static vec3_t ebpos = { 0,0,0 };
void misc::watermark() {
	if (!config::get().watermark)
		return;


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

	std::string time_str = time[0] + ":" + time[1] + ":" + time[2];


	int x, y;
	interfaces::engine->get_screen_size(x, y);

	draw_list->text(x - 5 - draw_list->get_text_width(("Tacohack - " + time_str).c_str(), draw_list->fonts.second_font), 5, draw_list->fonts.second_font, "Tacohack - " + time_str, color(255, 255, 255, 255));
	data::wtrmusicspecoff += 15;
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
	/*
	if (!csgo::local_player->is_alive())
		return;

	if(csgo::local_player->move_type() == movetype_ladder)
		srender::text(500, 50, srender::fonts::watermark_font, "on ladder", true, color(255, 255, 255, 100));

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
		return;

	vec3_t pos = csgo::local_player->abs_origin();

	//1
	trace_t trace1;
	ray_t ray1;
	ray1.initialize(pos + arrPoints[0], pos + arrPoints[0]);
	trace_filter_skip_one_entity filter1(csgo::local_player);
	interfaces::trace_ray->trace_ray(ray1, MASK_PLAYERSOLID_BRUSHONLY, &filter1, &trace1);

	//2
	trace_t trace2;
	ray_t ray2;
	ray2.initialize(pos + arrPoints[1], pos + arrPoints[1]);
	trace_filter_skip_one_entity filter2(csgo::local_player);
	interfaces::trace_ray->trace_ray(ray2, MASK_PLAYERSOLID_BRUSHONLY, &filter2, &trace2);

	//3
	trace_t trace3;
	ray_t ray3;
	ray3.initialize(pos + arrPoints[2], pos + arrPoints[2]);
	trace_filter_skip_one_entity filter3(csgo::local_player);
	interfaces::trace_ray->trace_ray(ray3, MASK_PLAYERSOLID_BRUSHONLY, &filter3, &trace3);

	//4
	trace_t trace4;
	ray_t ray4;
	trace_filter filter4;
	filter4.skip = csgo::local_player;
	ray4.initialize(pos + arrPoints[3], pos + arrPoints[3]);
	interfaces::trace_ray->trace_ray(ray4, MASK_PLAYERSOLID_BRUSHONLY, &filter4, &trace4);

	vec3_t uno, dos, tres, cuatro;
	if (interfaces::debug_overlay->world_to_screen(pos + arrPoints[0], uno) && interfaces::debug_overlay->world_to_screen(pos + arrPoints[1], dos) && interfaces::debug_overlay->world_to_screen(pos + arrPoints[2], tres) && interfaces::debug_overlay->world_to_screen(pos + arrPoints[3], cuatro)) {
		srender::line(uno.x, uno.y, dos.x, dos.y, color(255, 0, 0, 100));
		srender::line(dos.x, dos.y, tres.x, tres.y, color(0, 255, 0, 100));
		srender::line(tres.x, tres.y, cuatro.x, cuatro.y, color(0, 0, 255, 100));
		srender::line(cuatro.x, cuatro.y, uno.x, uno.y, color(255, 255, 255, 100));
		srender::text(uno.x, uno.y, srender::fonts::watermark_font, std::to_string(trace1.plane.normal.z), true, color(255, 255, 255, 100));
		srender::text(dos.x, dos.y, srender::fonts::watermark_font, std::to_string(trace2.plane.normal.z), true, color(255, 255, 255, 100));
		srender::text(tres.x, tres.y, srender::fonts::watermark_font, std::to_string(trace3.plane.normal.z), true, color(255, 255, 255, 100));
		srender::text(cuatro.x, cuatro.y, srender::fonts::watermark_font, std::to_string(trace4.plane.normal.z), true, color(255, 255, 255, 100));

	}*/
	/*
	std::array<vec3_t, 4U> arrPoints =
	{
		vec3_t(draw_vecmin.x, draw_vecmin.y, draw_vecmin.z),
		vec3_t(draw_vecmin.x, draw_vecmax.y, draw_vecmin.z),
		vec3_t(draw_vecmax.x, draw_vecmax.y, draw_vecmin.z),
		vec3_t(draw_vecmax.x, draw_vecmin.y, draw_vecmin.z)
	};

	if (arrPoints.data() == nullptr)
		return;
	vec3_t uno, dos, tres, cuatro;
	if (interfaces::debug_overlay->world_to_screen(draw_trace_pos + arrPoints[0], uno) && interfaces::debug_overlay->world_to_screen(draw_trace_pos + arrPoints[1], dos) && interfaces::debug_overlay->world_to_screen(draw_trace_pos + arrPoints[2], tres) && interfaces::debug_overlay->world_to_screen(draw_trace_pos + arrPoints[3], cuatro)) {
		srender::line(uno.x, uno.y, dos.x, dos.y, color(255, 0, 0, 255));
		srender::line(dos.x, dos.y, tres.x, tres.y, color(0, 255, 0, 255));
		srender::line(tres.x, tres.y, cuatro.x, cuatro.y, color(0, 0, 255, 255));
		srender::line(cuatro.x, cuatro.y, uno.x, uno.y, color(255, 255, 255, 255));
	}*/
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

			for (int ticksPredicted = 0; ticksPredicted < 128; ticksPredicted++)
			{
				vec3_t old_velocity = csgo::local_player->velocity();
				int old_flags = csgo::local_player->flags();
				vec3_t old_pos = csgo::local_player->origin();
				prediction::start(cmd);
				//globalStore::inEB = !surf_check(csgo::local_player->abs_origin());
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

	c_usercmd* cmd = data::get_cmd;
	int x, y;
	interfaces::engine->get_screen_size(x, y);
	int off = draw_list->get_text_width("W", draw_list->fonts.indicator_font);
	draw_list->text(x / 2, y - config::get().keystrokes_offset, draw_list->fonts.indicator_font, "W", cmd->buttons & in_forward ? color(255, 255, 255, 255) : color(255, 255, 255, 100), true, 0, color(0, 0, 0, 0));
	draw_list->text(x / 2 - off, y - config::get().keystrokes_offset + off, draw_list->fonts.indicator_font, "A", cmd->buttons & in_moveleft ? color(255, 255, 255, 255) : color(255, 255, 255, 100), true, 0, color(0, 0, 0, 0));
	draw_list->text(x / 2, y - config::get().keystrokes_offset + off, draw_list->fonts.indicator_font, "S", cmd->buttons & in_back ? color(255, 255, 255, 255) : color(255, 255, 255, 100), true, 0, color(0, 0, 0, 0));
	draw_list->text(x / 2 + off, y - config::get().keystrokes_offset + off, draw_list->fonts.indicator_font, "D", cmd->buttons & in_moveright ? color(255, 255, 255, 255) : color(255, 255, 255, 100), true, 0, color(0, 0, 0, 0));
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
			interfaces::chat->chatprintf(0, 0, " \x04 Tacohack \x08| Hit\x04 %s\x08 for\x04 %d\x08 damage (\x04%d\x08 remaining). \n", player_name.c_str(), damage, health);
			return;
		}

		auto hitgroup = hitgroup_name(hitbox);

		std::string player_name = info.name;

		interfaces::chat->chatprintf(0,0," \x04 Tacohack \x08| Hit\x04 %s\x08 in the \x04%s\x08 for\x04 %d\x08 damage (\x04%d\x08 remaining). \n", player_name.c_str(), hitgroup, damage, health);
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
		int x, y;
		interfaces::engine->get_screen_size(x, y);
		std::string finalStr;
		if (config::get().jumpbug && utilities::get_key(config::get().jumpbug_key, config::get().jumpbug_key_s))
			finalStr.append("jb");
		if (config::get().edgebug && utilities::get_key(config::get().edgebug_key, config::get().edgebug_key_s))
			finalStr.append("eb");
		if (config::get().edgejump && utilities::get_key(config::get().edgejump_key, config::get().edgejump_key_s))
			finalStr.append("ej");
		if (config::get().ljbind && utilities::get_key(config::get().ljbind_key, config::get().ljbind_key_s))
			finalStr.append("lj");
		if (config::get().minijump && utilities::get_key(config::get().minijump_key, config::get().minijump_key_s))
			finalStr.append("mj");
		if (config::get().ladderjump && utilities::get_key(config::get().ladderjump_key, config::get().ladderjump_key_s))
			finalStr.append("laj");
		if (config::get().autoduck && utilities::get_key(config::get().autoduck_key, config::get().autoduck_key_s))
			finalStr.append("ad");
		draw_list->text(x / 2, y - config::get().indicators_offset, draw_list->fonts.indicator_font, finalStr, color(255, 255, 255, 255), true);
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
	interfaces::chat->chatprintf(0, 0, " \x04 Tacohack \x08|\x04 %s\x08 voted %s\x08.\n", player.name, vote == 0 ? "\x04YES" : "\x02NO");
}

void misc::ladder_glide(c_usercmd* cmd) {
	const int move_type = csgo::local_player->move_type();

	if (move_type == movetype_ladder)
	{
		//cmd->buttons |= in_jump;
		//cmd->buttons |= in_moveleft;ss
	}
}