#pragma once
#include "../../../../dependencies/utilities/csgo.hpp"
#include "../../../../source-sdk/sdk.hpp"
#include "../../../config/config.h"
#include <Windows.h>
#include <vector>
class c_knifehook {
public:
	void knife_animation() noexcept;
};

extern c_knifehook knife_hook;