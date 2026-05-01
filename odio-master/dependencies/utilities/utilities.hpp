#pragma once
#include <cstdint>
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
	std::uint8_t* PatternScan(void* module, const char* signature);
	void apply_clan_tag(const char* name);
}
