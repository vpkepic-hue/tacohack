#include "events.hpp"
#include "../features.hpp"

#pragma comment(lib, "Winmm.lib")

hooked_events events;

void hooked_events::fire_game_event(i_game_event* event) noexcept {
	auto event_name = event->get_name();

	if (!strcmp(event_name, "player_hurt")) {
		misc::hit_info(event);
		misc::hit_sound(event);
	}
	if (strstr(event_name, "player_footstep")) {

	}
	if (strstr(event_name, "vote_cast")) {
		misc::vote_revealer(event);
	}
}

int hooked_events::get_event_debug_id(void) noexcept {
	return EVENT_DEBUG_ID_INIT;
}

void hooked_events::setup() noexcept {
	debug_id = EVENT_DEBUG_ID_INIT;
	interfaces::event_manager->add_listener(this, "player_hurt", false);
	interfaces::event_manager->add_listener(this, "item_purchase", false);
	interfaces::event_manager->add_listener(this, "player_footstep", false);
	interfaces::event_manager->add_listener(this, "player_death", false);
	interfaces::event_manager->add_listener(this, "vote_cast", false);
	printf("Events initialized!\n");
}

void hooked_events::release() noexcept {
	//crash: For some reason there is a crash here
	/*
	Exception thrown: read access violation.
    interfaces::event_manager was 0x1726C4C8.
	*/
	interfaces::event_manager->remove_listener(this);
}
