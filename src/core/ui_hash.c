#include "core/ui_hash.h"

#include "constants/ui_constants.h"

gf_id _gf_hash_str(const char *str)
{
	gf_id hash = GF_FNV_OFFSET_BASIS;
	while (*str) {
		hash ^= (uint8_t)(*str++);
		hash *= GF_FNV_PRIME;
	}
	return hash;
}
