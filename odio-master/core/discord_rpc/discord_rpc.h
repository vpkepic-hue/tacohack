#pragma once
#include "Includes/discord_register.h"
#include <Windows.h>
#include "Includes/discord_rpc.h"
#include "singleton.h"

class CDiscord : public CSingleton<CDiscord>
{
public:
    void Initialize();
    void Update();
    void Shutdown();

    //Nigger
    ;
};