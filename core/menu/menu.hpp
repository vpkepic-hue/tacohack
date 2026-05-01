#pragma once
#include "../../dependencies/utilities/csgo.hpp"
#include "gui.hpp"
#include "variables.hpp"
#include "../vars.h"

namespace menu {
	inline int current_tab{0};
	inline bool reloadfonts;
	inline bool uninject;
	void render();
};
