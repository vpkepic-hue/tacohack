#pragma once
#include "../../../dependencies/utilities/csgo.hpp"

namespace prediction {
	void start(c_usercmd* cmd);
	void end();

	inline player_move_data data;
	inline float old_cur_time;
	inline float old_frame_time;
	inline int* prediction_random_seed;
	void restoreentitytopredictedframe(int predictedFrame) noexcept;
	inline vec3_t origin;
	inline vec3_t velocity;
	inline int flags;
};