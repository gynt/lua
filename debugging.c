#include "debugging.h"
#include "lstate.h"

#include <stdbool.h>

int cDebugging_check_sanity_allgc(lua_State* L) {
	global_State* g = G(L);
	GCObject** p;
	__try {
		for (p = &g->allgc; p != NULL; p = &(*p)->next) { /* empty */ }
		return true;
	}
	__except (1) {
		return false;
	}
}

int luaDebugging_check_sanity_allgc(lua_State* L) {
	global_State* g = G(L);
	GCObject** p;
	if (cDebugging_check_sanity_allgc(L) == true) {
		lua_pushboolean(L, true);
		return 1;
	}
	return luaL_error(L, "luaDebugging_check_sanity_allgc: not sane");
}