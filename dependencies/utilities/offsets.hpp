#pragma once
#include <vector>
#include <string>

// Alternative signature system with fallback patterns
// If primary signature fails, try fallback patterns

namespace offsets {
    struct signature_t {
        const char* name;
        const char* module;
        std::vector<const char*> patterns;
    };

    // Interface signatures with fallbacks
    inline signature_t client_state = {
        "ClientState",
        "engine.dll",
        {
            "A1 ? ? ? ? 33 D2 6A 00 6A 00 33 C9 89 B0",  // Primary
            "A1 ? ? ? ? 8B 80 ? ? ? ? C3",                // Fallback 1
            "A1 ? ? ? ? 8B 88 ? ? ? ? 85 C9"              // Fallback 2
        }
    };

    inline signature_t directx = {
        "DirectX",
        "shaderapidx9.dll",
        {
            "A1 ? ? ? ? 50 8B 08 FF 51 0C",
            "A1 ? ? ? ? 50 8B 08 FF 51 0C 8B 16"
        }
    };

    inline signature_t input = {
        "Input",
        "client.dll",
        {
            "B9 ? ? ? ? F3 0F 11 04 24 FF 50 10",
            "B9 ? ? ? ? 8B 40 38 FF D0 84 C0 0F 85"
        }
    };

    inline signature_t glow_manager = {
        "GlowManager",
        "client.dll",
        {
            "0F 11 05 ? ? ? ? 83 C8 01",
            "0F 11 05 ? ? ? ? 83 C8 01 C7 05 ? ? ? ? 00 00 00 00",
            "A1 ? ? ? ? A8 01 75 4B"
        }
    };

    inline signature_t move_helper = {
        "MoveHelper",
        "client.dll",
        {
            "8B 0D ? ? ? ? 8B 46 08 68",                      // Primary (working)
            "8B 0D ? ? ? ? 8B 45 ? 51",                       // Fallback 1
            "8B 0D ? ? ? ? 8B 45 ? 51 8B 4E 04 89 02 8B 46", // Fallback 2 (old)
            "8B 0D ? ? ? ? 8B 45 ? 51 8B 4E 04"              // Fallback 3
        }
    };

    inline signature_t weapon_system = {
        "WeaponSystem",
        "client.dll",
        {
            "8B 35 ? ? ? ? FF 10 0F B7 C0",
            "8B 35 ? ? ? ? FF 10 0F B7 C0 50"
        }
    };

    inline signature_t render_beams = {
        "RenderBeams",
        "client.dll",
        {
            "B9 ? ? ? ? A1 ? ? ? ? FF 10 A1 ? ? ? ? B9",
            "A1 ? ? ? ? B9 ? ? ? ? FF 10 C3 CC CC CC CC CC CC CC CC CC CC CC CC CC CC A1"
        }
    };

    inline signature_t find_hud_element = {
        "FindHudElement",
        "client.dll",
        {
            "55 8B EC 53 8B 5D 08 56 57 8B F9 33 F6 39",
            "55 8B EC 53 8B 5D 08 56 57 8B F9 33 F6 39 77 28"
        }
    };

    inline signature_t set_angles = {
        "SetAngles",
        "client.dll",
        {
            "55 8B EC 83 E4 F8 83 EC 64 53 56 57 8B F1",
            "55 8B EC 83 E4 F8 83 EC 64 53 56 57 8B F1 E8"
        }
    };

    inline signature_t set_position = {
        "SetPosition",
        "client.dll",
        {
            "55 8B EC 83 E4 F8 51 53 56 57 8B F1 E8",
            "55 8B EC 83 E4 F8 51 53 56 57 8B F1 E8 ? ? ? ? 8B 7D 08"
        }
    };

    inline signature_t is_reloading = {
        "IsReloading",
        "client.dll",
        {
            "C6 87 ? ? ? ? ? 8B 06 8B CE FF 90",
            "C6 87 ? ? ? ? ? 8B 06 8B CE FF 90 ? ? ? ? 8B 86"
        }
    };

    inline signature_t prediction_seed = {
        "PredictionSeed",
        "client.dll",
        {
            "8B 0D ? ? ? ? BA ? ? ? ? E8 ? ? ? ? 83 C4 04",
            "A3 ? ? ? ? 66 0F 6E 86"
        }
    };

    inline signature_t check_file_crcs = {
        "CheckFileCRCs",
        "engine.dll",
        {
            "55 8B EC 81 EC ? ? ? ? 53 8B D9 89 5D F8 80",
            "55 8B EC 81 EC ? ? ? ? 53 8B D9 89 5D F8"
        }
    };

    inline signature_t modify_eye_position = {
        "ModifyEyePosition",
        "client.dll",
        {
            "55 8B EC 83 E4 F8 83 EC 70 56 57 8B F9 89 7C 24 14 83 7F 60",
            "55 8B EC 83 E4 F8 83 EC 70 56 57 8B F9 89 7C 24 14"
        }
    };

    inline signature_t clan_tag = {
        "ClanTag",
        "engine.dll",
        {
            "53 56 57 8B DA 8B F9 FF 15",
            "53 56 57 8B DA 8B F9 FF 15 ? ? ? ? 6A 24"
        }
    };

    inline signature_t no_smoke = {
        "NoSmoke",
        "client.dll",
        {
            "A3 ? ? ? ? 57 8B CB",
            "55 8B EC 83 EC 08 8B 15 ? ? ? ? 0F 57 C0"
        }
    };

    inline signature_t load_skybox = {
        "LoadSkybox",
        "engine.dll",
        {
            "55 8B EC 81 EC ? ? ? ? 56 57 8B F9 C7 45",
            "55 8B EC 81 EC ? ? ? ? 56 57 8B F9"
        }
    };

    inline signature_t item_system = {
        "ItemSystem",
        "client.dll",
        {
            "E8 ? ? ? ? FF 76 0C 8D 48 04 E8",
            "E8 ? ? ? ? 0F B7 0F"
        }
    };

    inline signature_t clip_trace = {
        "ClipTrace",
        "client.dll",
        {
            "53 8B DC 83 EC 08 83 E4 F0 83 C4 04 55 8B 6B 04 89 6C 24 04 8B EC 81 EC ? ? ? ? 8B 43 10",
            "53 8B DC 83 EC 08 83 E4 F0 83 C4 04 55 8B 6B 04"
        }
    };

    inline signature_t breakable = {
        "Breakable",
        "client.dll",
        {
            "55 8B EC 51 56 8B F1 85 F6 74 68 83 BE",
            "55 8B EC 51 56 8B F1 85 F6 74 68"
        }
    };

    inline signature_t accept_match = {
        "AcceptMatch",
        "client.dll",
        {
            "55 8B EC 83 E4 F8 8B 4D 08 BA ? ? ? ? E8 ? ? ? ? 85 C0 75 12",
            "55 8B EC 83 E4 F8 8B 4D 08 BA ? ? ? ?"
        }
    };
}
