#include "discord_rpc.h"
#include "../../dependencies/utilities/csgo.hpp"
#include "../menu/variables.hpp"
#include "../config/config.h"

void CDiscord::Initialize()
{
    DiscordEventHandlers Handle;
    memset(&Handle, 0, sizeof(Handle));

    //Set this to whatever you need it to be.
    Discord_Initialize("1047438410748538893", &Handle, 1, NULL);
}


void CDiscord::Update()
{
    static bool init = false;
    if (config::get().discordrpc)
    {
    if (!init){
    Initialize();
    init = true;
}    
    DiscordRichPresence discordPresence;
    memset(&discordPresence, 0, sizeof(discordPresence));
    static auto elapsed = std::time ( nullptr );

    discordPresence.largeImageText = "best movement cheat #XVA";
    discordPresence.state = "probably on saturn.pro";
    discordPresence.largeImageKey = "https://raw.githubusercontent.com/AshtonVNL/odiofiles/main/funnydog.jpg";
    discordPresence.startTimestamp = elapsed;
    discordPresence.smallImageKey = "https://raw.githubusercontent.com/AshtonVNL/odiofiles/main/funnydog.jpg";
    discordPresence.smallImageText = "boom headshot take that stupid ni-";
    Discord_UpdatePresence(&discordPresence);
    } else {
        Shutdown(); 
        init = false;
    }
}

void CDiscord::Shutdown()
{
    Discord_ClearPresence();
    Discord_Shutdown();
}
