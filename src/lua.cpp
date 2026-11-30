#include <iostream>

#include "lualib.hpp"

namespace lua {

void setGlobal(lua::str name, lua::all value) {
	globals.push_back({name, value});
}
lua::State* newstate() {
	lua::State* L = luaL_newstate();
	luaL_openlibs(L);
	return L;
}
int run(lua::str file) {
	for (u64 i = 0; i < globals.size(); i++) {
		auto [name, value] = globals.at(i);
		if (std::holds_alternative<lua::str>(value))
			lua_pushstring(lua::L, std::get<lua::str>(value).c_str());
		else if (std::holds_alternative<lua::integer>(value))
			lua_pushinteger(lua::L, std::get<lua::integer>(value));
		else if (std::holds_alternative<lua::num>(value))
			lua_pushnumber(lua::L, std::get<lua::num>(value));
		else if (std::holds_alternative<lua::boolean>(value))
			lua_pushboolean(lua::L, std::get<lua::boolean>(value));
		lua_setglobal(lua::L, name.c_str());
	}
	if (luaL_loadfile(lua::L, file.c_str()) ||
		lua_pcall(lua::L, 0, 1, 0)) {
		std::cout << "Could not load '" << file << "':\n"
				  << lua_tostring(lua::L, -1) << "\n";
		return 0;
	}
	return 1;
}
void runString(lua::str string) {
	for (u64 i = 0; i < globals.size(); i++) {
		auto [name, value] = globals.at(i);
		if (std::holds_alternative<lua::str>(value))
			lua_pushstring(lua::L, std::get<lua::str>(value).c_str());
		else if (std::holds_alternative<lua::integer>(value))
			lua_pushinteger(lua::L, std::get<lua::integer>(value));
		else if (std::holds_alternative<lua::num>(value))
			lua_pushnumber(lua::L, std::get<lua::num>(value));
		else if (std::holds_alternative<lua::boolean>(value))
			lua_pushboolean(lua::L, std::get<lua::boolean>(value));
		lua_setglobal(lua::L, name.c_str());
	}
	if (luaL_loadstring(lua::L, string.c_str()) ||
		lua_pcall(lua::L, 0, 1, 0)) {
		std::cout << "Could not run '" << string << "':\n"
				  << lua_tostring(lua::L, -1) << "\n";
		lua::end(1);
	}
}
void close() {
	lua_close(lua::L);
}
void end(lua::integer code = 0) {
	lua::close();
	exit(code);
}

// USEFUL FUNCTIONS
lua::integer tointeger(lua::integer idx) { return lua_tointeger(lua::L, idx); }
lua::boolean toboolean(lua::integer idx) { return lua_toboolean(lua::L, idx); }
lua::num	 tonumber(lua::integer idx) { return lua_tonumber(lua::L, idx); }
lua::str	 tostring(lua::integer idx) { return std::string(lua_tostring(lua::L, idx)); }
lua::boolean isstring(lua::integer idx) { return lua_isstring(lua::L, idx); }
lua::boolean isnumber(lua::integer idx) { return lua_isnumber(lua::L, idx); }
lua::boolean isboolean(lua::integer idx) { return lua_isboolean(lua::L, idx); }
lua::boolean isinteger(lua::integer idx) { return lua_isinteger(lua::L, idx); }
void		 pop(lua::integer n) { lua_pop(lua::L, n); }

// ARRAY AND TABLE
lua::integer getlen(lua::integer idx) {
	lua_len(lua::L, idx);
	lua::integer len = lua::tointeger();
	lua::pop();
	return len;
}
void getfield(lua::str field, lua::integer idx) {
	lua_getfield(lua::L, idx, field.c_str());
}

lua::multi geti(lua::integer pos, lua::integer idx) {
	lua_geti(lua::L, idx, pos);
	return {lua::tointeger(), lua::tonumber(), lua::tostring(), lua::toboolean()};
}
void seti(lua::integer pos, lua::integer idx) {
	lua_seti(lua::L, idx, pos);
}

// RAW
lua::multi r_geti(lua::integer pos, lua::integer idx) {
	lua_rawgeti(lua::L, idx, pos);
	return {lua::tointeger(), lua::tonumber(), lua::tostring(), lua::toboolean()};
}
void r_seti(lua::integer pos, lua::integer idx) {
	lua_rawseti(lua::L, idx, pos);
}

};	// namespace lua
