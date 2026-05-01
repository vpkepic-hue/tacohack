#include "../features.hpp"
#include "../../config/config.h"
#include "../../../core/menu/gui.hpp"

int offset;

struct box
{
    int x, y, w, h;
    box() = default;
    box(const int x, const int y, const int w, const int h)
    {
        this->x = x;
        this->y = y;
        this->w = w;
        this->h = h;
    }
};
bool get_playerbox(entity_t* ent, box& in) {
    vec3_t origin, min, max, flb, brt, blb, frt, frb, brb, blt, flt;
    float left, top, right, bottom;

    origin = ent->get_absolute_origin();
    min = ent->collideable()->mins() + origin;
    max = ent->collideable()->maxs() + origin;

    vec3_t points[] = {
        vec3_t(min.x, min.y, min.z),
        vec3_t(min.x, max.y, min.z),
        vec3_t(max.x, max.y, min.z),
        vec3_t(max.x, min.y, min.z),
        vec3_t(max.x, max.y, max.z),
        vec3_t(min.x, max.y, max.z),
        vec3_t(min.x, min.y, max.z),
        vec3_t(max.x, min.y, max.z)
    };

    if (!interfaces::debug_overlay->world_to_screen(points[3], flb) || !interfaces::debug_overlay->world_to_screen(points[5], brt)
        || !interfaces::debug_overlay->world_to_screen(points[0], blb) || !interfaces::debug_overlay->world_to_screen(points[4], frt)
        || !interfaces::debug_overlay->world_to_screen(points[2], frb) || !interfaces::debug_overlay->world_to_screen(points[1], brb)
        || !interfaces::debug_overlay->world_to_screen(points[6], blt) || !interfaces::debug_overlay->world_to_screen(points[7], flt))
        return false;

    vec3_t arr[] = { flb, brt, blb, frt, frb, brb, blt, flt };

    left = flb.x;
    top = flb.y;
    right = flb.x;
    bottom = flb.y;

    for (int i = 1; i < 8; i++) {
        if (left > arr[i].x)
            left = arr[i].x;
        if (bottom < arr[i].y)
            bottom = arr[i].y;
        if (right < arr[i].x)
            right = arr[i].x;
        if (top > arr[i].y)
            top = arr[i].y;
    }

    in.x = (int)left;
    in.y = (int)top;
    in.w = int(right - left);
    in.h = int(bottom - top);

    return true;
}

float temp_alpha[65];
int temp_alpha2[65];
int main_alpha[65];
void visuals::run()
{
    if (!interfaces::engine->is_connected() || !interfaces::engine->is_in_game() || !csgo::local_player)
        return;

    for (int i = 1; i <= interfaces::globals->max_clients; i++) {
        auto entity = reinterpret_cast<player_t*>(interfaces::entity_list->get_client_entity(i));

        if (!entity || entity == csgo::local_player || entity->health() <= 0)
            continue;

        if (entity->team() == csgo::local_player->team())
            continue;

        constexpr float frequency = 1.f / 0.65f;
        float step = frequency * interfaces::globals->frame_time;
        entity->dormant() ? temp_alpha[entity->index()] -= step : temp_alpha[entity->index()] += step;
        temp_alpha[entity->index()] = std::clamp(temp_alpha[entity->index()], 0.f, 1.f);
        temp_alpha2[entity->index()] = 0xff * temp_alpha[entity->index()];

        main_alpha[entity->index()] = std::clamp(temp_alpha2[entity->index()], 0, 255);

        if (temp_alpha2[entity->index()] <= 0)
            continue;
        if (config::get().radar)
            entity->spotted() = true;
        visuals::player_rendering(entity);
        if (config::get().oof_arrows)
            visuals::oof_arrows(entity);
    }

    for (int i = 0; i < interfaces::entity_list->get_highest_index(); i++) {
        auto entity = reinterpret_cast<player_t*>(interfaces::entity_list->get_client_entity(i));

        if (entity && entity != csgo::local_player) {
            auto client_class = entity->client_class();
            auto model_name = interfaces::model_info->get_model_name(entity->model());
             //bombtimer(entity);
             dropped_weapons(entity);
        }
    }
}

void visuals::player_rendering(player_t* entity) {
    offset = 0;
    player_info_t info;
    interfaces::engine->get_player_info(entity->index(), &info);

    box bbox;
    if (!get_playerbox(entity, bbox))
        return;

    if (config::get().boxesp)
    {
        srender::rect(bbox.x - 1, bbox.y - 1, bbox.w + 2, bbox.h + 2, color::black(main_alpha[entity->index()]));
        srender::rect(bbox.x + 1, bbox.y + 1, bbox.w - 2, bbox.h - 2, color::black(main_alpha[entity->index()]));
        srender::rect(bbox.x, bbox.y, bbox.w, bbox.h, color(config::get().boxesp_clr[0] * 255, config::get().boxesp_clr[1] * 255, config::get().boxesp_clr[2] * 255, main_alpha[entity->index()]));
    }

    if (config::get().nameesp) {
        if (!info.name)
            return;
        srender::text(bbox.x + (bbox.w / 2), bbox.y - 13,srender::fonts::watermark_font, info.name, true, color(config::get().nameesp_clr[0] * 255, config::get().nameesp_clr[1] * 255, config::get().nameesp_clr[2] * 255, main_alpha[entity->index()]));
    }

    if (config::get().healthesp) {
        box temp(bbox.x - 6, bbox.y + (bbox.h - bbox.h * (std::clamp<int>(entity->health(), 0, 100.f) / 100.f)), 2, bbox.h * (std::clamp<int>(entity->health(), 0, 100) / 100.f) - (entity->health() >= 100 ? 0 : -1));
        box temp_bg(bbox.x - 6, bbox.y, 2, bbox.h);

        auto health_color = color((255 - entity->health() * 2.55), (entity->health() * 2.55), 0, main_alpha[entity->index()]);

        if (entity->health() > 100)
            health_color = color(255, 255, 255, main_alpha[entity->index()]);

        std::string healtht = std::to_string(entity->health());
        if (config::get().healthesp_s == 0 )
        {
            srender::filled_rect(temp_bg.x - 1, temp_bg.y - 1, temp_bg.w + 2, temp_bg.h + 2, color(0, 0, 0, main_alpha[entity->index()]));
            srender::filled_rect(temp.x, temp.y, temp.w, temp.h, color(health_color));
            if (entity->health() < 100)
              srender::text(temp_bg.x + (temp.w / 2), temp.y - (srender::get_text_size(srender::fonts::watermark_font, healtht) * 0.5).y, srender::fonts::watermark_font, healtht, true, color(255, 255, 255, main_alpha[entity->index()]));

        }
        else if (config::get().healthesp_s == 1) {
            srender::text(bbox.x + (bbox.w / 2), bbox.y + bbox.h + 1, srender::fonts::watermark_font, healtht + " HP", true, color(255, 255, 255, main_alpha[entity->index()]));
            offset += 13;
        }

    }
     if (config::get().weaponesp) {


        auto weapon = entity->active_weapon();
        if (!weapon)
            return;

        auto weapon_data = weapon->get_weapon_data();
        if (!weapon_data)
            return;

        srender::text(bbox.x + (bbox.w / 2), bbox.h + bbox.y + 1 + offset, srender::fonts::watermark_font, weapon->weapon_name_definition(), true, color(255, 255, 255, main_alpha[entity->index()]));
        offset += 13;
     } 

     if (config::get().boneesp){


         auto p_studio_hdr = interfaces::model_info->get_studio_model(entity->model());
         if (!p_studio_hdr)
             return;

         vec3_t v_parent, v_child, s_parent, s_child;

         for (int i = 0; i < p_studio_hdr->bones_count; i++) {
             studio_bone_t* bone = p_studio_hdr->bone(i);
             if (!bone)
                 return;

             if (bone && (bone->flags & BONE_USED_BY_HITBOX) && (bone->parent != -1)) {
                 v_child = entity->get_bone_position(i);
                 v_parent = entity->get_bone_position(bone->parent);

                 if (interfaces::debug_overlay->world_to_screen(v_parent, s_parent) && interfaces::debug_overlay->world_to_screen(v_child, s_child))
                     srender::line(s_parent[0], s_parent[1], s_child[0], s_child[1], color(255, 255, 255, main_alpha[entity->index()]));
             }
         }
     }
}

void visuals::glow() {
    if (!config::get().glow && !config::get().invisibleglow && !config::get().dropped_weapon_glow)
        return;
 
    if (!csgo::local_player || !interfaces::engine->is_connected() || !interfaces::engine->is_in_game())
        return;

    for (int i = 0; i < interfaces::glow_manager->size; i++) {
        auto& glow = interfaces::glow_manager->objects[i];
        if (glow.unused())
            continue;

        auto glow_entity = reinterpret_cast<player_t*>(glow.entity);
        auto client_class = glow_entity->client_class();
        if (!glow_entity || glow_entity->dormant())
            continue;

        auto is_enemy = glow_entity->team() != csgo::local_player->team();
        auto is_teammate = glow_entity->team() == csgo::local_player->team();

        switch (client_class->class_id) {
        case class_ids::ccsplayer:
            if (is_enemy) {
                if (config::get().glow && !config::get().glow_invisible_clr)
                    glow.set(config::get().glow_visible_clr[0], config::get().glow_visible_clr[1], config::get().glow_visible_clr[2], config::get().glow_visible_clr[3]);
                else if (config::get().glow && config::get().glow_invisible_clr)
                {
                    if (glow_entity->visible())
                        glow.set(config::get().glow_visible_clr[0], config::get().glow_visible_clr[1], config::get().glow_visible_clr[2], config::get().glow_visible_clr[3]);
                    else
                        glow.set(config::get().glow_invisible_clr[0], config::get().glow_invisible_clr[1], config::get().glow_invisible_clr[2], config::get().glow_invisible_clr[3]);
                }
            }
        }

        if (client_class->class_id == cak47 || client_class->class_id == cdeagle || client_class->class_id >= cweaponaug && client_class->class_id <= cweaponxm1014) {
            if (config::get().dropped_weapon_glow) {
                glow.set(config::get().dropped_weapon_glow_clr[0], config::get().dropped_weapon_glow_clr[1], config::get().dropped_weapon_glow_clr[2], config::get().dropped_weapon_glow_clr[3]);
            }
        }
    }
}

void visuals::flashalpha() {
    if (config::get().flashalpha <= 0)
        return;

    if (!interfaces::engine->is_connected() || !interfaces::engine->is_in_game() || !csgo::local_player)
        return;

    csgo::local_player->flash_alpha() = config::get().flashalpha;
}

void visuals::nosmoke() {
	static auto linegoesthrusmoke = utilities::pattern_scan("client.dll", "A3 ? ? ? ? 57 8B CB");
	static bool set = true;
	std::vector<const char*> vistasmoke_wireframe =

	{
		"particle/vistasmokev1/vistasmokev1_smokegrenade",
	};

	std::vector<const char*> vistasmoke_nodraw =
	{
		"particle/vistasmokev1/vistasmokev1_fire",
		"particle/vistasmokev1/vistasmokev1_emods",
		"particle/vistasmokev1/vistasmokev1_emods_impactdust",
	};

	if (!config::get().nosmoke)
	{
		if (set)
		{
			for (auto material_name : vistasmoke_wireframe)
			{
				i_material* smoke = interfaces::material_system->find_material(material_name, TEXTURE_GROUP_OTHER);
				smoke->set_material_var_flag(material_var_wireframe, false);
			}
			for (auto material_name : vistasmoke_nodraw)
			{
				i_material* smoke = interfaces::material_system->find_material(material_name, TEXTURE_GROUP_OTHER);
				smoke->set_material_var_flag(material_var_no_draw, false);
			}
			set = false;
		}
		return;
	}

	set = true;

	for (auto mat_s : vistasmoke_wireframe)
	{
		i_material* smoke = interfaces::material_system->find_material(mat_s, TEXTURE_GROUP_OTHER);
		smoke->set_material_var_flag(material_var_wireframe, true);
	}

	for (auto mat_n : vistasmoke_nodraw)
	{
		i_material* smoke = interfaces::material_system->find_material(mat_n, TEXTURE_GROUP_OTHER);
		smoke->set_material_var_flag(material_var_wireframe, true);
	}

	static auto smokecout = *(DWORD*)(linegoesthrusmoke + 0x1);
	*(int*)(smokecout) = 0;
}

void visuals::fog() {
    static auto fog_override = interfaces::console->get_convar("fog_override"); //-V807

    if (!config::get().fog)
    {
        fog_override->set_value(0);
        return;
    }
     fog_override->set_value(1);

    static auto fog_start = interfaces::console->get_convar("fog_start");

     fog_start->set_value(0);

    static auto fog_end = interfaces::console->get_convar("fog_end");

    fog_end->set_value(config::get().fog_distance);

    static auto fog_maxdensity = interfaces::console->get_convar("fog_maxdensity");

    fog_maxdensity->set_value((float)config::get().fog_density * 0.01f);

    int red = config::get().fog_color[0] * 255;
    int green = config::get().fog_color[1] * 255;
    int blue = config::get().fog_color[2] * 255;
    char buffer_color[12];
    sprintf_s(buffer_color, 12, "%i %i %i", red, green, blue);

    static auto fog_color = interfaces::console->get_convar("fog_color");

    fog_color->set_value(buffer_color);
}

vec3_t Origin_old(0, 0, 0);
int Tick;
int IgonreTicks = 0;
int Velocity_old = 0;

void trails::trail () {
    if (!config::get().trails)
        return;
    if (!csgo::local_player || !interfaces::engine->is_in_game() || !interfaces::engine->is_connected() || !csgo::local_player->is_alive())
        return;

    const int move_type = csgo::local_player->move_type();
 

    auto pLocal = reinterpret_cast<player_t*>(interfaces::entity_list->get_client_entity(interfaces::engine->get_local_player()));
    if (!pLocal)
        return;

    vec3_t LocalOrigin = csgo::local_player->origin();
    int LocalVelocity = pLocal->velocity().length_2d();

    if (!(pLocal->flags() & fl_onground) && Tick == 0) {

        int red, green, blue, alpha;

        red = config::get().trails_clr1[0] * 255;
        green = config::get().trails_clr1[1] * 255;
        blue = config::get().trails_clr1[2] * 255;
        alpha = config::get().trails_clr1[3] * 255;


        if (pLocal->flags() & fl_ducking) {
            red = config::get().trails_clr2[0] * 255;
            green = config::get().trails_clr2[1] * 255;
            blue = config::get().trails_clr2[2] * 255;
            alpha = config::get().trails_clr2[3] * 255;
        }

        BeamInfo_t BeamInfo;
        BeamInfo.m_nType = 0;
        BeamInfo.m_pszModelName = "sprites/purplelaser1.vmt";
        BeamInfo.m_nModelIndex = -1;
        BeamInfo.m_flHaloScale = 0.0;
        BeamInfo.m_flLife = 2.5f;
        BeamInfo.m_flWidth = 5;
        BeamInfo.m_flEndWidth = 5;
        BeamInfo.m_flFadeLength = 0.0;
        BeamInfo.m_flAmplitude = 2.0;
        BeamInfo.m_flBrightness = alpha;
        BeamInfo.m_flSpeed = 0.5;
        BeamInfo.m_nStartFrame = 0.;
        BeamInfo.m_flFrameRate = 0.;
        BeamInfo.m_flRed = red;
        BeamInfo.m_flGreen = green;
        BeamInfo.m_flBlue = blue;
        BeamInfo.m_nSegments = 2;
        BeamInfo.m_bRenderable = true;
        BeamInfo.m_nFlags = 0;
        BeamInfo.m_vecStart = Origin_old;
        BeamInfo.m_vecEnd = LocalOrigin;

        Beam_t* myBeam = interfaces::render_beams->create_beam_point(BeamInfo);
        if (myBeam && !(move_type == movetype_ladder || move_type == movetype_noclip || move_type == movetype_observer)) {
            interfaces::render_beams->draw_beam(myBeam);
        }

        Velocity_old = LocalVelocity;

    }
    if (Tick == 0) {
        Origin_old = LocalOrigin;
        Tick = IgonreTicks + 1;
    }
    Tick = Tick - 1;
}

void rotate(std::array< vec2_t, 3 >& points, float rotation)
{
    const auto points_center = (points.at(0) + points.at(1) + points.at(2)) / 3;
    for (auto& point : points) {
        point -= points_center;

        const auto temp_x = point.x;
        const auto temp_y = point.y;

        const auto theta = DEG2RAD(rotation);
        const auto c = cos(theta);
        const auto s = sin(theta);

        point.x = temp_x * c - temp_y * s;
        point.y = temp_x * s + temp_y * c;

        point += points_center;
    }
   
}

void visuals::oof_arrows(player_t* player) {
    int width, height;
    interfaces::engine->get_screen_size(width, height);
    vec3_t screen_point;
    interfaces::debug_overlay->world_to_screen(player->origin(), screen_point);
    if (screen_point.x < 0 || screen_point.y < 0 || screen_point.x > width || screen_point.y > height)
    {
        vec3_t viewangles;

        interfaces::engine->get_view_angles(viewangles);

        const auto screen_center = vec2_t(width * .5f, height * .5f);
        const auto angle_yaw_rad = DEG2RAD(viewangles.y - math::calculate_angle(csgo::local_player->get_eye_pos(), player->get_hitbox_position(2)).y - 90);

        int radius = config::get().oof_arrows_dist;
        int size = config::get().oof_arrows_size;

        const auto new_point_x = screen_center.x + ((((width - (size * 3)) * .5f) * (radius / 100.0f)) * cos(angle_yaw_rad)) + (int)(6.0f * (((float)size - 4.f) / 16.0f));
        const auto new_point_y = screen_center.y + ((((height - (size * 3)) * .5f) * (radius / 100.0f)) * sin(angle_yaw_rad));

        std::array< vec2_t, 3 >points{ vec2_t(new_point_x - size, new_point_y - size),
            vec2_t(new_point_x + size, new_point_y),
            vec2_t(new_point_x - size, new_point_y + size) };

        rotate(points, viewangles.y - math::calculate_angle(csgo::local_player->get_eye_pos(), player->get_hitbox_position(2)).y - 90);
        srender::draw_filled_triangle(points, player->visible() ? color(config::get().oof_arrows_clr[0] * 255, config::get().oof_arrows_clr[1] * 255, config::get().oof_arrows_clr[2] * 255, config::get().oof_arrows_clr[3] * 255) : color(config::get().oof_arrows_clr2[0] * 255, config::get().oof_arrows_clr2[1] * 255, config::get().oof_arrows_clr2[2] * 255, config::get().oof_arrows_clr2[3] * 255));
    }
}

void visuals::force_crosshair() {
    if (!csgo::local_player)
        return;
    static auto weapon_debug_spread_show = interfaces::console->get_convar("weapon_debug_spread_show");
    weapon_debug_spread_show->set_value(csgo::local_player->is_scoped() || !config::get().force_crosshair ? 0 : 3);

}

void visuals::dropped_weapons(player_t* entity){
    if (!config::get().dropped_weapon_box && !config::get().dropped_weapon_name && !csgo::local_player)
        return;

    auto class_id = entity->client_class()->class_id;
    auto model_name = interfaces::model_info->get_model_name(entity->model());
    auto weapon = entity;
    if (!entity || !weapon || !class_id)
        return;

    box bbox;
    if (get_playerbox(weapon, bbox) && strstr(model_name, "models/weapons/w_") && strstr(model_name, "_dropped.mdl")) {
        auto wpn = (weapon_t*)entity;
        if (!wpn)
            return;

        if (config::get().dropped_weapon_box)
        {
            srender::rect(bbox.x - 1, bbox.y - 1, bbox.w + 2, bbox.h + 2, color::black(config::get().dropped_weapon_box_clr[3] * 255));
            srender::rect(bbox.x + 1, bbox.y + 1, bbox.w - 2, bbox.h - 2, color::black(config::get().dropped_weapon_box_clr[3] * 255));
            srender::rect(bbox.x, bbox.y, bbox.w, bbox.h, color(config::get().dropped_weapon_box_clr[0] * 255, config::get().dropped_weapon_box_clr[1] * 255, config::get().dropped_weapon_box_clr[2] * 255, config::get().dropped_weapon_box_clr[3] * 255));
        }
        if (config::get().dropped_weapon_name)
            srender::text(bbox.x + (bbox.w / 2), bbox.y - 13, srender::fonts::watermark_font, wpn->weapon_name_definition().c_str(), true, color(config::get().dropped_weapon_name_clr[0] * 255, config::get().dropped_weapon_name_clr[1] * 255, config::get().dropped_weapon_name_clr[2] * 255, config::get().dropped_weapon_name_clr[3] * 255));

    }
}

void visuals::bombtimer(player_t* entity) {
   /* auto class_id = entity->client_class()->class_id;
    auto model_name = interfaces::model_info->get_model_name(entity->model());
    auto weapon = entity;
    if (!entity || !weapon || !class_id || !class_id != cplantedc4)
        return;*/
    srender::text(100, 100, srender::fonts::watermark_font, "drawing", false, color(255, 255, 255, 255));
   /* if (entity->c4_is_ticking())
        srender::text(100, 120, srender::fonts::watermark_font, "bomb planted", false, color(255, 255, 255, 255));*/
}
bool update = false;
void visuals::skybox_changer()
{
    if (!csgo::local_player)
        update = true;
    static auto load_skybox = reinterpret_cast<void(__fastcall*)(const char*)>(utilities::pattern_scan("engine.dll", "55 8B EC 81 EC ? ? ? ? 56 57 8B F9 C7 45"));
    static const auto sv_skyname = interfaces::console->get_convar("sv_skyname");
    static std::string skybox_name;
    static int saved_skybox = config::get().skybox;
    switch (config::get().skybox)
    {
    case 1:
        skybox_name = "cs_tibet";
        break;
    case 2:
        skybox_name = "cs_baggage_skybox_";
        break;
    case 3:
        skybox_name = "italy";
        break;
    case 4:
        skybox_name = "jungle";
        break;
    case 5:
        skybox_name = "office";
        break;
    case 6:
        skybox_name = "sky_cs15_daylight01_hdr";
        break;
    case 7:
        skybox_name = "sky_cs15_daylight02_hdr";
        break;
    case 8:
        skybox_name = "vertigoblue_hdr";
        break;
    case 9:
        skybox_name = "vertigo";
        break;
    case 10:
        skybox_name = "sky_day02_05_hdr";
        break;
    case 11:
        skybox_name = "nukeblank";
        break;
    case 12:
        skybox_name = "sky_venice";
        break;
    case 13:
        skybox_name = "sky_cs15_daylight03_hdr";
        break;
    case 14:
        skybox_name = "sky_cs15_daylight04_hdr";
        break;
    case 15:
        skybox_name = "sky_csgo_cloudy01";
        break;
    case 16:
        skybox_name = "sky_csgo_night02";
        break;
    case 17:
        skybox_name = "sky_csgo_night02b";
        break;
    case 18:
        skybox_name = "sky_csgo_night_flat";
        break;
    case 19:
        skybox_name = "sky_dust";
        break;
    case 20:
        skybox_name = "vietnam";
        break;
    }
    if (csgo::local_player && (update || saved_skybox != config::get().skybox))
    {
        if (config::get().skybox == 0)
            load_skybox(sv_skyname->string);
        else
            load_skybox(skybox_name.c_str());
        saved_skybox = config::get().skybox;
    }
}

void visuals::aspect_ratio() {
    static auto r_aspectratio = interfaces::console->get_convar("r_aspectratio");

       r_aspectratio->set_value(float(config::get().aspect_ratio * 0.1));
}