#include "../dependencies/utilities/csgo.hpp"
#include "../dependencies/utilities/utilities.hpp"
#include "../core/vars.h"
#include "config/config.h"
#include "menu/menu.hpp"
#include "features/cheats/skins/knifehook.hpp"

unsigned long WINAPI initialize(void* instance) {
	while (!GetModuleHandleA("serverbrowser.dll"))
		Sleep(200);

	// Patch function that blocks team selection - CRITICAL FIX
	LPCWSTR modules[]{ L"client.dll", L"engine.dll", L"server.dll", L"studiorender.dll", L"materialsystem.dll" };
	long long patch = 0x69690004C201B0;
	for (auto base : modules) {
		auto addr = utilities::pattern_scan_module(GetModuleHandleW(base), "55 8B EC 56 8B F1 33 C0 57 8B 7D 08");
		if (addr) {
			WriteProcessMemory(GetCurrentProcess(), addr, &patch, 5, 0);
		}
	}

#if DEBUG
	console::initialize("csgo-cheat console");
#endif
	try {
		interfaces::initialize();
		hooks::initialize();
		srender::initialize();
		manager::get().setup_config();
		manager::get().config_files();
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
}

unsigned long WINAPI release() {
	hooks::release();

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
