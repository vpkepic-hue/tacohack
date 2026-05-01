#include "../dependencies/utilities/csgo.hpp"
#include "../core/vars.h"
#include "config/config.h"
#include "menu/menu.hpp"
#include "features/cheats/skins/knifehook.hpp"
#include "../dependencies/utilities/utilities.hpp"
#include "discord_rpc/discord_rpc.h"

unsigned long WINAPI initialize(void* instance) {
	while (!GetModuleHandleA("serverbrowser.dll"))
		Sleep(200);

	LPCWSTR modules[]{ L"client.dll", L"engine.dll", L"server.dll", L"studiorender.dll", L"materialsystem.dll" };
	long long patch = 0x69690004C201B0;
	for (auto base : modules) WriteProcessMemory(GetCurrentProcess(), utilities::PatternScan(GetModuleHandleW(base), "55 8B EC 56 8B F1 33 C0 57 8B 7D 08"), &patch, 5, 0);
	std::cout << "";

	try {
		interfaces::initialize();
		hooks::initialize();
		srender::initialize();
		manager::get().setup_config();
		manager::get().config_files();
		CDiscord::Get().Initialize();

		//knife_hook.knife_animation();
	}

	catch (const std::runtime_error & error) {	
		MessageBoxA(nullptr, error.what(), "csgo-cheat error!", MB_OK | MB_ICONERROR);
		FreeLibraryAndExitThread(static_cast<HMODULE>(instance), 0);
	}

	while (!menu::uninject)
		std::this_thread::sleep_for(std::chrono::milliseconds(50));

	//close menu so input is restored to user in the hooks::paint_traverse::hook hook.
	variables::menu::opened = false;

	FreeLibraryAndExitThread(static_cast<HMODULE>(instance), 0);

#if (_DEBUG)
	while (!GetAsyncKeyState(VK_F11))
		std::this_thread::sleep_for(std::chrono::milliseconds(50));
	    menu::uninject;
		variables::menu::opened = false;


	FreeLibraryAndExitThread(static_cast<HMODULE>(instance), 0);
#endif
}

unsigned long WINAPI release() {
	hooks::release();
	CDiscord::Get().Shutdown();

#ifdef _DEBUG
	console::release();
#endif

	return TRUE;
}

std::int32_t WINAPI DllMain(const HMODULE instance [[maybe_unused]], const unsigned long reason, const void* reserved [[maybe_unused]] ) {
	DisableThreadLibraryCalls(instance);

	switch (reason) {
	case DLL_PROCESS_ATTACH: {
		if (auto handle = CreateThread(nullptr, NULL, initialize, instance, NULL, nullptr))
			CloseHandle(handle);

		break;
	}

	case DLL_PROCESS_DETACH: {
		release();
		break;
	}
	}

	return true;
}
