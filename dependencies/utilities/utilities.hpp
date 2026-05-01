#pragma once
#include <cstdint>
#include <vector>
#include "../../source-sdk/math/vector3d.hpp"

namespace utilities {
	template< typename t >
	__forceinline static t call_virtual( void *name, int offset ) {
		int *table = *( int ** ) name;
		int address = table[ offset ];
		return ( t ) ( address );
	}
	bool get_key(int key, int style);
	std::uint8_t* pattern_scan(const char* module_name, const char* signature) noexcept;
	std::uint8_t* pattern_scan_silent(const char* module_name, const char* signature) noexcept;
	std::uint8_t* pattern_scan_with_fallback(const char* module_name, const std::vector<const char*>& signatures) noexcept;
	std::uint8_t* pattern_scan_module(void* module_handle, const char* signature) noexcept;
	void apply_clan_tag(const char* name);
}
