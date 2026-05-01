#include "../features.hpp"
#include <iostream>
#include <cmath>
#include "../../config/config.h"

float FloatMax(float value1, float value2)
{
	if (value1 >= value2)
	{
		return value1;
	}
	return value2;
}

//variables
float distance = 0;
int pre = 0;
int max = 0;
int strafes = 0;
int sync = 0;
float height = 0.0;
//variables to calculate the other variables abover
vec3_t jump_positions[1];
bool last_jumping = false;
float jumpbugz;
int bhops = 0;
bool jumpbug = false;
bool strafe_left;
bool strafe_right;
//calculate height?
bool calcheight;
vec3_t jumpposheight;
int syncticks;
int durationticks;
int durationticks2;
int lastvelosynced;
double lol = 0.0;
int savedongroundtick;
bool jumpbugbool;
int saved_tick_count_air;
bool bhop;
bool multibhop;

void jumpstats::jumpstats_getbhop(c_usercmd* cmd) {
	if (!config::get().jumpstats)
		return;
	//have to get bhop after the main js function cuz it will show bh on lj if you bh.
	if (data::edgebugged)
		jumpstats::resetjumpstats();
	// Movetype
	const int move_type = csgo::local_player->move_type();
	if (move_type == movetype_ladder || move_type == movetype_noclip || move_type == movetype_observer) {
		jumpstats::resetjumpstats();
		return;
	}

	//jb detect
	if (!(csgo::local_player->flags() & fl_onground))
	{
		if (csgo::local_player->velocity().z < jumpbugz)
		{
			jumpbugz = csgo::local_player->velocity().z;
			jumpbugbool = true;
		}
		if (csgo::local_player->velocity().z > jumpbugz && jumpbugbool == true)
		{
			strafes = 0;
			strafe_left = false;
			strafe_right = false;
			syncticks = 0;
			durationticks = 0;
			durationticks2 = 0;
			pre = round(csgo::local_player->velocity().length_2d());
			jump_positions[0] = vec3_t(csgo::local_player->abs_origin());
			jumpbug = true;
			jumpbugbool = false;

		}
	}
	else if (!jumpbug)
	{
		jumpbugbool = false;
	}

	//bhop detection
	if ((csgo::local_player->flags() & fl_onground) && (cmd->buttons & in_jump)) {
		bhops += 1;
		jumpbugz = 0;
	}

	//bhop
	if (bhops == 1) {
		bhop = true;
	}
	else {
		bhop = false;
	}

	//multibhop
	if (bhops > 1) {
		multibhop = true;
	}
	else {
		multibhop = false;
	}
	//resettings stats
	if (bhops >= 0 && interfaces::globals->tick_count - saved_tick_count_air > 1)
		bhops = 0;
}

void jumpstats::jumpstats(c_usercmd* cmd) {
	if (!config::get().jumpstats)
		return;
	// Movetype
	const int move_type = csgo::local_player->move_type();
	if (move_type == movetype_ladder || move_type == movetype_noclip || move_type == movetype_observer) {
		jumpstats::resetjumpstats();
		return;
	}

	//initialization
	vec3_t velocity = csgo::local_player->velocity();
	bool landed = false;


	//get jumppos after jump, this works instead of jumppositions
	if (cmd->buttons & in_jump && !calcheight)
	{
		jumpposheight = csgo::local_player->origin();
		calcheight = true;
	}

	// If we are jumping
	if (!(csgo::local_player->flags() & fl_onground)) {

		saved_tick_count_air = interfaces::globals->tick_count;


		//strafes
		//check which strafe is first
		if (cmd->mousedx < lol && !strafe_right && !strafe_left)
			strafe_right = true;
		else if (cmd->mousedx > lol && !strafe_right && !strafe_left)
			strafe_left = true;

		//check what direction is the strafe
		if (cmd->mousedx < lol && !strafe_right && strafe_left)
		{
			strafe_right = true;
			strafe_left = false;
			strafes++;
		}
		else if (cmd->mousedx > lol && strafe_right && !strafe_left) {
			strafe_right = false;
			strafe_left = true;
			strafes++;
		}

		//gather data for sync
		if (interfaces::globals->tick_count != durationticks2)
		{
			durationticks = interfaces::globals->tick_count - savedongroundtick;
			syncticks += round(velocity.length_2d()) > lastvelosynced ? 1 : 0;
			lastvelosynced = round(velocity.length_2d());
			durationticks2 = interfaces::globals->tick_count;
		}

		//max
		max = FloatMax(max, round(velocity.length_2d()));

		//height
		height = FloatMax(height, csgo::local_player->origin().z - jumpposheight.z + 4.5999);

		if (!last_jumping)
		{
			// Save our current location
			jump_positions[0] = vec3_t(csgo::local_player->origin());
			// Save our velocity before jumping, called pre speed, yea, smol brains won't know this
			pre = round(velocity.length_2d());
		}

		// Update our jumping state
		last_jumping = true;
		return;
	}


	// If isn't jumping
	if (csgo::local_player->flags() & fl_onground)
	{
		savedongroundtick = interfaces::globals->tick_count;

		// And we were jumping before
		if (last_jumping)
		{
			// Then save our location and change the landing state
			landed = true;
			jump_positions[1] = vec3_t(csgo::local_player->origin());
		}
		// Update the jumping state
		last_jumping = false;
	}

	//check if we hit the ground
	if (!landed)
		return;

	//distance
	distance = (32.0 + (sqrt(pow(jump_positions[1].x - jump_positions[0].x, 2.0) + pow(jump_positions[1].y - jump_positions[0].y, 2.0))));

	//calculate sync
	sync = ((float)syncticks / (float)durationticks * 100.f);

	//optimization
	if (pre > 250 && pre < 253)
		pre = 250;
	if (sync >= 100.f)
		sync = 100.f;

	//print out stats
	if (distance > 200.f && distance < 280.f && jump_positions[1].z - jump_positions[0].z <= 64.f && jump_positions[1].z - jump_positions[0].z >= -8.f)
	{
		if (bhop && !multibhop && !jumpbug) {
			height -= 3.2f;
			distance += 2.7f;
			if (distance >= 245.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08|\x0E BH\x08: \x0E%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 240.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08|\x10 BH\x08: \x10%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 235.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08|\x02 BH\x08: \x02%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 233.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08|\x04 BH\x08: \x04%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 230.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08|\x0B BH\x08: \x0B%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08|\x08 BH\x08: \x08%.1f \x08| \x0B%i \x08Strafes \x08| \x0C%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);

		}
		else if (multibhop && !bhop && !jumpbug) {
			height -= 3.5f;
			distance += 4.2f;
			if (distance >= 245.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x0EMBH\x08: \x0E%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 248.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x10MBH\x08: \x10%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 245.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x02MBH\x08: \x02%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 240.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x04MBH\x08: \x04%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 235.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x0BMBH\x08: \x0B%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x08MBH\x08: \x08%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);

		}
		else if (jumpbug && !bhop && !multibhop) {
			height -= 4.6f;
			distance += 1.4f;
			if (distance >= 268.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x0EJB\x08: \x0E%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 265.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x10JB\x08: \x10%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 263.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x02JB\x08: \x02%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 260.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x04JB\x08: \x04%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 255.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x0BJB\x08: \x0B%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x08JB\x08: \x08%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);

		}
		else if (!jumpbug && !bhop && !multibhop) {
			height -= 4.6f;
			distance += 4.6f;
			if (distance >= 245.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x0ELJ\x08: \x0E%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 243.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x10LJ\x08: \x10%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 240.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x02LJ\x08: \x02%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 235.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x04LJ\x08: \x04%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else if (distance >= 230.f)
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x0BLJ\x08: \x0B%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
			else
				interfaces::chat->chatprintf(0, 0, " \x0C Odio \x08| \x08LJ\x08: \x08%.1f \x08| \x0B%i \x08Strafes \x08| \x0B%i \x08/ \x0B%i \x08Speed \x08| \x0B%.1f \x08Height", distance, strafes, pre, max, height);
		}
	}

	jumpstats::resetjumpstats();
}

void jumpstats::resetjumpstats() {
	distance = 0;
	pre = 0;
	max = 0;
	strafes = 1;
	sync = 0;
	height = 0.0f;
	syncticks = 0;
	durationticks = 0;
	lastvelosynced = 0;
	savedongroundtick = 0;
	durationticks2 = 0;
	calcheight = false; strafe_left = false; strafe_right = false;
	jumpbugz = 0;
	jumpbug = false;
}
