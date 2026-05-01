#include "../features.hpp"
#include "../../config/config.h"

__forceinline float get_fov(vec3_t local, vec3_t point, vec3_t view)
{
	vec3_t angle = math::calculate_angle(local, point);
	auto dif = view - angle;
	auto norm = dif;
	norm.clamp();
	auto len = norm.length_sqr();



	return len;
}

namespace backtrack
{
	std::vector<c_record> records[65];



	void create_move(c_usercmd* cmd, player_t* local)
	{
		int closest = -1;
		float delta = FLT_MAX;

		auto view = cmd->viewangles;

		for (int i = 1; i <= 64; i++)
		{
			auto ent = reinterpret_cast<player_t*>(interfaces::entity_list->get_client_entity(i));

			if (!ent)
			{
				if (!records[i].empty())
				{
					records[i].clear();
				}

				continue;
			}

			if (!ent->health())
			{
				if (!records[i].empty())
				{
					records[i].clear();
				}

				continue;
			}

			if (!config::get().backtrack)
			{
				if (!records[i].empty())
				{
					records[i].clear();
				}

				return;
			}

			records[i].insert(records[i].begin(), c_record(cmd->tick_count, ent->get_bone_position(8), ent->abs_origin()));

			if (records[i].size() > config::get().backtrack_time)
			{
				records[i].pop_back();
			}

			if (!ent->setup_bones(records[i].front().m_matrix, 128, bone_used_by_anything, 0.f))
			{
				continue;
			}

			auto fov = get_fov(local->get_eye_pos(), ent->get_eye_pos(), view);
			if (fov < delta)
			{
				closest = i;
				delta = fov;
			}
		}

		int index = 0;

		if (closest != -1)
		{
			for (uint32_t i = 0; i < records[closest].size(); i++)
			{
				float fov = get_fov(local->get_eye_pos(), records[closest][i].m_headpos, view);

				if (fov < delta)
				{
					index = i;
					delta = fov;
				}
			}

			if (index && cmd->buttons & in_attack && !config::get().aimbot) 
			{
				cmd->tick_count = records[closest].at(index).m_tickcount;
			}
		}
	}
}