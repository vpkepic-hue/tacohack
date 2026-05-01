#include "config.h"

#define master config::get( )

void manager::setup_config()
{
	setup_item(&master.bunnyhop, false, "bunnyhop");
	setup_item(&master.velocityind, false, "velocityind");
	setup_item(&master.velocityind_offset, 150, "velocityind_offset");
	setup_item(&master.staminaind, false, "staminaind");
	setup_item(&master.staminaind_offset, 122, "staminaind_offset");
	setup_item(&master.ind_style, 1, "ind_style");
	setup_item(&master.jumpbug, false, "jumpbug");
	setup_item(&master.jumpbug_key, 0, "jumpbug_key");
	setup_item(&master.jumpbug_key_s, 1, "jumpbug_key_s");
	setup_item(&master.edgebug, false, "edgebug");
	setup_item(&master.lock_mouse_on_eb, false, "lock_mouse_on_eb");
	setup_item(&master.edgebug_key, 0, "edgebug_key");
	setup_item(&master.edgebug_key_s, 1, "edgebug_key_s");
	setup_item(&master.eb_lock_speed, 0, "eb_lock_speed");
	setup_item(&master.edgejump, false, "edgejump");
	setup_item(&master.edgejump_key, 0, "edgejump_key");
	setup_item(&master.edgejump_key_s, 1, "edgejump_key_s");
	setup_item(&master.flashalpha, 100, "flashalpha");
	setup_item(&master.glow, false, "glow");
	setup_item(&master.invisibleglow, false, "invisibleglow");
	setup_item(&master.nosmoke, false, "nosmoke");
	setup_item(&master.disablepanoramablur, false, "disablepanoramablur");
	setup_item(&master.staminagraph, false, "staminagraph");
	setup_item(&master.velocitygraph, false, "velocitygraph");
	setup_item(&master.graph_w, 300, "graph_w");
	setup_item(&master.graph_y, 900, "graph_y");
	setup_item(&master.boxesp, false, "boxesp");
	setup_item(&master.nameesp, false, "nameesp");
	setup_item(&master.healthesp, false, "healthesp");
	setup_item(&master.spectatorlist, false, "spectatorlist");
	setup_item(&master.edgebugdetection, false, "edgebugdetection");
	setup_item(&master.edgebugeffect, false, "edgebugeffect");
	setup_item(&master.ljbind , false, "ljbind");
	setup_item(&master.ljbind_key, 0, "ljbind_key");
	setup_item(&master.ljbind_key_s, 1, "ljbind_key_s");
	setup_item(&master.aimbot, false, "aimbot");
	setup_item(&master.aimbot_key, 0, "aimbot_key");
	setup_item(&master.aimbot_key_s, 1, "aimbot_key_s");
	setup_item(&master.aimbot_silent, false, "aimbot_silent");
	setup_item(&master.rcs, false, "rcs");
	setup_item(&master.autoaccept, false, "autoaccept");
	setup_item(&master.clantag, false, "clantag");
	setup_item(&master.fog, false, "fog");
	setup_item(&master.fog_distance, 0, "fog_distance");
	setup_item(&master.fog_density, 100, "fog_density");
	setup_item(&master.indicator_size, 25, "indicator_size");
	setup_item(&master.jumpstats, false, "jumpstats");
	setup_item(&master.backtrack_time, 12, "backtrack_time");
	setup_item(&master.backtrack, false, "backtrack");
	setup_item(&master.backtrack_chams, false, "backtrack_chams");
	setup_item(&master.watermark, true, "watermark");
	setup_item(&master.fastduck, false, "fastduck");
	setup_item(&master.namespam, false, "namespam");
	setup_item(&master.trails, false, "trails");
	setup_item(&master.healthesp_s, 0, "healthesp_s");
	setup_item(&master.weaponesp, false, "weaponesp");
	setup_item(&master.oof_arrows_dist, 24, "oof_arrows_dist");
	setup_item(&master.oof_arrows_size, 2, "oof_arrows_size");
	setup_item(&master.oof_arrows, false, "oof_arrows");
	setup_item(&master.visible_chams, false, "visible_chams");
	setup_item(&master.invisible_chams, false, "invisible_chams");
	setup_item(&master.rainbow_velocity, false, "rainbow_velocity");
	setup_item(&master.spotify, false, "spotify");
	setup_item(&master.untoggle_on_lj, false, "untoggle_on_lj");
	setup_item(&master.boneesp, false, "boneesp");
	setup_item(&master.keystrokes, false, "keystrokes");
	setup_item(&master.keystrokes_offset, 0, "keystrokes_offset");
	setup_item(&master.force_crosshair, false, "force_crosshair");
	setup_item(&master.minijump, false, "minijump");
	setup_item(&master.minijump_key, 0, "minijump_key");
	setup_item(&master.minijump_key_s, 1, "minijump_key_s");
	setup_item(&master.hit_info, false, "hit_info");
	setup_item(&master.hit_sound_style, 0, "hit_sound_style");
	setup_item(&master.hit_sound, false, "hit_sound");
	setup_item(&master.knifechanger, false, "knifechanger");
	setup_item(&master.knife, 0, "knife");
	setup_item(&master.knife_skin, 0, "knife_skin");
	setup_item(&master.indicators_offset, 300, "indicators_offset");
	setup_item(&master.indicators, 0, "indicators");
	setup_item(&master.non_sticky_aimbot, false, "non_sticky_aimbot");
	setup_item(&master.dropped_weapon_box, false, "dropped_weapon_box");
	setup_item(&master.dropped_weapon_glow, false, "dropped_weapon_glow");
	setup_item(&master.dropped_weapon_name, false, "dropped_weapon_name");
	setup_item(&master.fps_boost, false, "fps_boost");
	setup_item(&master.custom_hud, false, "custom_hud");
	setup_item(&master.hit_marker, false, "hit_marker");
	setup_item(&master.nadepred, false, "nadepred");

	setup_item(&master.pistol_autowall, false, "pistol_autowall");
	setup_item(&master.pistol_autowall_dmg, 0, "pistol_autowall_dmg");
	setup_item(&master.pistol_aimbot_fov, 0, "pistol_aimbot_fov");
	setup_item(&master.pistol_hitbox, 0, "pistol_hitbox");
	setup_item(&master.pistol_smoothing, 0, "pistol_smoothing");

	setup_item(&master.heavy_pistol_autowall, false, "heavy_pistol_autowall");
	setup_item(&master.heavy_pistol_autowall_dmg, 0, "heavy_pistol_autowall_dmg");
	setup_item(&master.heavy_pistol_aimbot_fov, 0, "heavy_pistol_aimbot_fov");
	setup_item(&master.heavy_pistol_hitbox, 0, "heavy_pistol_hitbox");
	setup_item(&master.heavy_pistol_smoothing, 0, "heavy_pistol_smoothing");

	setup_item(&master.shotgun_autowall, false, "shotgun_autowall");
	setup_item(&master.shotgun_autowall_dmg, 0, "shotgun_autowall_dmg");
	setup_item(&master.shotgun_aimbot_fov, 0, "shotgun_aimbot_fov");
	setup_item(&master.shotgun_hitbox, 0, "shotgun_hitbox");
	setup_item(&master.shotgun_smoothing, 0, "shotgun_smoothing");

	setup_item(&master.heavy_autowall, false, "heavy_autowall");
	setup_item(&master.heavy_autowall_dmg, 0, "heavy_autowall_dmg");
	setup_item(&master.heavy_aimbot_fov, 0, "heavy_aimbot_fov");
	setup_item(&master.heavy_hitbox, 0, "heavy_hitbox");
	setup_item(&master.heavy_smoothing, 0, "heavy_smoothing");

	setup_item(&master.smg_autowall, false, "smg_autowall");
	setup_item(&master.smg_autowall_dmg, 0, "smg_autowall_dmg");
	setup_item(&master.smg_aimbot_fov, 0, "smg_aimbot_fov");
	setup_item(&master.smg_hitbox, 0, "smg_hitbox");
	setup_item(&master.smg_smoothing, 0, "smg_smoothing");

	setup_item(&master.rifle_autowall, false, "rifle_autowall");
	setup_item(&master.rifle_autowall_dmg, 0, "rifle_autowall_dmg");
	setup_item(&master.rifle_aimbot_fov, 0, "rifle_aimbot_fov");
	setup_item(&master.rifle_hitbox, 0, "rifle_hitbox");
	setup_item(&master.rifle_smoothing, 0, "rifle_smoothing");

	setup_item(&master.sniper_autowall, false, "sniper_autowall");
	setup_item(&master.sniper_autowall_dmg, 0, "sniper_autowall_dmg");
	setup_item(&master.sniper_aimbot_fov, 0, "sniper_aimbot_fov");
	setup_item(&master.sniper_hitbox, 0, "sniper_hitbox");
	setup_item(&master.sniper_smoothing, 0, "sniper_smoothing");

	setup_item(&master.autosniper_autowall, false, "autosniper_autowall");
	setup_item(&master.autosniper_autowall_dmg, 0, "autosniper_autowall_dmg");
	setup_item(&master.autosniper_aimbot_fov, 0, "autosniper_aimbot_fov");
	setup_item(&master.autosniper_hitbox, 0, "autosniper_hitbox");
	setup_item(&master.autosniper_smoothing, 0, "autosniper_smoothing");

	setup_item(&master.radar, false, "radar");
	setup_item(&master.rankreveal, false, "rankreveal");

	setup_item(&master.blockbot, false, "blockbot");
	setup_item(&master.blockbot_key, 0, "blockbot_key");
	setup_item(&master.blockbot_key_s, 1, "blockbot_key_s");

	setup_item(&master.ladderjump, false, "ladderjump");
	setup_item(&master.ladderjump_key, 0, "ladderjump_key");
	setup_item(&master.ladderjump_key_s, 1, "ladderjump_key_s");

	setup_item(&master.skybox, 0, "skybox");
	setup_item(&master.knife_seed, 0, "knife_seed");

	setup_item(&master.vote_revealer, false, "vote_revealer");

	setup_item(&master.autoduck, false, "autoduck");
	setup_item(&master.autoduck_key, 0, "autoduck_key");
	setup_item(&master.autoduck_key_s, 1, "autoduck_key_s");

	setup_item(&master.aspect_ratio, 0, "aspect_ratio");
	setup_item(&master.indicator_font, "Verdana Bold", "indicator_font");
	setup_item(&master.esp_font, "Tahoma", "esp_font");
	setup_item(&master.esp_font_size, 12, "esp_font_size");

	setup_item(&master.ladder_glide, false, "ladder_glide");
	setup_item(&master.ladder_glide_key, 0, "ladder_glide_key");
	setup_item(&master.ladder_glide_key_s, 1, "ladder_glide_key_s");
	setup_item(&master.ladder_glide_lock, false, "ladder_glide_lock");

	setup_item(&master.scaleform_enabled, false, "scaleform_enabled");

	/*COLORS*/
	setup_item(&master.glow_visible_clr[0], 0.999f, "glow_visible_clrr");
	setup_item(&master.glow_visible_clr[1], 0.999f, "glow_visible_clrg");
	setup_item(&master.glow_visible_clr[2], 0.999f, "glow_visible_clrb");
	setup_item(&master.glow_visible_clr[3], 0.999f, "glow_visible_clra");
	setup_item(&master.glow_invisible_clr[0], 0.999f, "glow_invisible_clrr");
	setup_item(&master.glow_invisible_clr[1], 0.999f, "glow_invisible_clrg");
	setup_item(&master.glow_invisible_clr[2], 0.999f, "glow_invisible_clrb");
	setup_item(&master.glow_invisible_clr[3], 0.999f, "glow_invisible_clra");
	setup_item(&master.velocity_graph_clr[0], 0.999f, "velocity_graph_clrr");
	setup_item(&master.velocity_graph_clr[1], 0.999f, "velocity_graph_clrg");
	setup_item(&master.velocity_graph_clr[2], 0.999f, "velocity_graph_clrb");
	setup_item(&master.velocity_graph_clr[3], 0.999f, "velocity_graph_clra");
	setup_item(&master.stamina_graph_clr[0], 0.650f, "stamina_graph_clrr");
	setup_item(&master.stamina_graph_clr[1], 0.561f, "stamina_graph_clrg");
	setup_item(&master.stamina_graph_clr[2], 0.949f, "stamina_graph_clrb");
	setup_item(&master.stamina_graph_clr[3], 0.999f, "stamina_graph_clra");
	setup_item(&master.boxesp_clr[0], 0.999f, "boxesp_clrr");
	setup_item(&master.boxesp_clr[1], 0.999f, "boxesp_clrg");
	setup_item(&master.boxesp_clr[2], 0.999f, "boxesp_clrb");
	setup_item(&master.boxesp_clr[3], 0.999f, "boxesp_clra");
	setup_item(&master.nameesp_clr[0], 0.999f, "nameesp_clrr");
	setup_item(&master.nameesp_clr[1], 0.999f, "nameesp_clrg");
	setup_item(&master.nameesp_clr[2], 0.999f, "nameesp_clrb");
	setup_item(&master.nameesp_clr[3], 0.999f, "nameesp_clra");
	setup_item(&master.fog_color[0], 0.999f, "fog_colorR");
	setup_item(&master.fog_color[1], 0.999f, "fog_colorG");
	setup_item(&master.fog_color[2], 0.999f, "fog_colorB");
	setup_item(&master.fog_color[3], 0.999f, "fog_colorA");
	setup_item(&master.backtrack_chams_clr1[0], 0.999f, "backtrack_chams_clr1r");
	setup_item(&master.backtrack_chams_clr1[1], 0.999f, "backtrack_chams_clr1g");
	setup_item(&master.backtrack_chams_clr1[2], 0.999f, "backtrack_chams_clr1b");
	setup_item(&master.backtrack_chams_clr1[3], 0.999f, "backtrack_chams_clr1a");
	setup_item(&master.backtrack_chams_clr2[0], 0.999f, "backtrack_chams_clr2r");
	setup_item(&master.backtrack_chams_clr2[1], 0.999f, "backtrack_chams_clr2g");
	setup_item(&master.backtrack_chams_clr2[2], 0.999f, "backtrack_chams_clr2b");
	setup_item(&master.backtrack_chams_clr2[3], 0.999f, "backtrack_chams_clr2a");
	setup_item(&master.trails_clr1[0], 0.f, "trails_clr1r");
	setup_item(&master.trails_clr1[1], 0.999f, "trails_clr1g");
	setup_item(&master.trails_clr1[2], 0.f, "trails_clr1b");
	setup_item(&master.trails_clr1[3], 0.999f, "trails_clr1a");
	setup_item(&master.trails_clr2[0], 0.999f, "trails_clr2r");
	setup_item(&master.trails_clr2[1], 0.f, "trails_clr2g");
	setup_item(&master.trails_clr2[2], 0.f, "trails_clr2b");
	setup_item(&master.trails_clr2[3], 0.999f, "trails_clr2a");
	setup_item(&master.oof_arrows_clr[0], 0.999f, "oof_arrows_clrr");
	setup_item(&master.oof_arrows_clr[1], 0.999f, "oof_arrows_clrg");
	setup_item(&master.oof_arrows_clr[2], 0.999f, "oof_arrows_clrb");
	setup_item(&master.oof_arrows_clr[3], 0.999f, "oof_arrows_clra");
	setup_item(&master.oof_arrows_clr2[0], 0.999f, "oof_arrows_clrr2");
	setup_item(&master.oof_arrows_clr2[1], 0.999f, "oof_arrows_clrg2");
	setup_item(&master.oof_arrows_clr2[2], 0.999f, "oof_arrows_clrb2");
	setup_item(&master.oof_arrows_clr2[3], 0.999f, "oof_arrows_clra2");
	setup_item(&master.visible_chams_clr[0], 0.999f, "visible_chams_clrr");
	setup_item(&master.visible_chams_clr[1], 0.999f, "visible_chams_clrg");
	setup_item(&master.visible_chams_clr[2], 0.999f, "visible_chams_clrb");
	setup_item(&master.visible_chams_clr[3], 1.f, "visible_chams_clra");
	setup_item(&master.invisible_chams_clr[0], 0.999f, "invisible_chams_clrr");
	setup_item(&master.invisible_chams_clr[1], 0.999f, "invisible_chams_clrg");
	setup_item(&master.invisible_chams_clr[2], 0.999f, "invisible_chams_clrb");
	setup_item(&master.invisible_chams_clr[3], 1.f, "invisible_chams_clra");
	setup_item(&master.dropped_weapon_box_clr[0], 0.999f, "dropped_weapon_box_clrr");
	setup_item(&master.dropped_weapon_box_clr[1], 0.999f, "dropped_weapon_box_clrg");
	setup_item(&master.dropped_weapon_box_clr[2], 0.999f, "dropped_weapon_box_clrb");
	setup_item(&master.dropped_weapon_box_clr[3], 0.999f, "dropped_weapon_box_clra");
	setup_item(&master.dropped_weapon_name_clr[0], 0.999f, "dropped_weapon_name_clrr");
	setup_item(&master.dropped_weapon_name_clr[1], 0.999f, "dropped_weapon_name_clrg");
	setup_item(&master.dropped_weapon_name_clr[2], 0.999f, "dropped_weapon_name_clrb");
	setup_item(&master.dropped_weapon_name_clr[3], 0.999f, "dropped_weapon_name_clra");
	setup_item(&master.dropped_weapon_glow_clr[0], 0.999f, "dropped_weapon_glow_clrr");
	setup_item(&master.dropped_weapon_glow_clr[1], 0.999f, "dropped_weapon_glow_clrg");
	setup_item(&master.dropped_weapon_glow_clr[2], 0.999f, "dropped_weapon_glow_clrb");
	setup_item(&master.dropped_weapon_glow_clr[3], 0.999f, "dropped_weapon_glow_clra");
	setup_item(&master.hit_marker_clr[0], 0.999f, "hit_marker_clrr");
	setup_item(&master.hit_marker_clr[1], 0.999f, "hit_marker_clrg");
	setup_item(&master.hit_marker_clr[2], 0.999f, "hit_marker_clrb");
	setup_item(&master.hit_marker_clr[3], 0.999f, "hit_marker_clra");
	setup_item(&master.spectatorlist_clr[0] , 0.999f, "spectatorlist_clrr");
	setup_item(&master.spectatorlist_clr[1], 0.999f, "spectatorlist_clrg");
	setup_item(&master.spectatorlist_clr[2], 0.999f, "spectatorlist_clrb");
	setup_item(&master.spectatorlist_clr[3], 0.999f, "spectatorlist_clra");

	setup_item(&master.plus_velo_clr[0], 0.2509f, "plus_velo_clrr");
	setup_item(&master.plus_velo_clr[1], 0.999f, "plus_velo_clrg");
	setup_item(&master.plus_velo_clr[2], 0.3098f, "plus_velo_clrb");
	setup_item(&master.plus_velo_clr[3], 0.999f, "plus_velo_clra");

	setup_item(&master.even_velo_clr[0], 0.988f, "even_velo_clrr");
	setup_item(&master.even_velo_clr[1], 0.7294f, "even_velo_clrg");
	setup_item(&master.even_velo_clr[2], 0.0117f, "even_velo_clrb");
	setup_item(&master.even_velo_clr[3], 0.999f, "even_velo_clra");

	setup_item(&master.minus_velo_clr[0], 0.999f, "minus_velo_clrr");
	setup_item(&master.minus_velo_clr[1], 0.49019f, "minus_velo_clrg");
	setup_item(&master.minus_velo_clr[2], 0.49019f, "minus_velo_clrb");
	setup_item(&master.minus_velo_clr[3], 0.999f, "minus_velo_clra");

	setup_item(&master.stamina_clr[0], 0.7843f, "stamina_clrr");
	setup_item(&master.stamina_clr[1], 0.7843f, "stamina_clrg");
	setup_item(&master.stamina_clr[2], 0.7843f, "stamina_clrb");
	setup_item(&master.stamina_clr[3], 0.999f, "stamina_clra");
}
// 0.7843