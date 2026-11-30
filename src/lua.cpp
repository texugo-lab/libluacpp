#include <iostream>

#include "lualib.hpp"

namespace lua {

void setGlobal(lua::str name, lua::all value) {
	globalValues.push_back(value);
	globalNames.push_back(name);
}
lua::integer newstate() {
	lua::State* L = luaL_newstate();
	luaL_openlibs(L);
	Ls.push_back(L);
	Li = Ls.size() - 1;
	return Li;
}
int run(lua::str file) {
	for (u64 i = 0; i < globalNames.size(); i++) {
		lua::str name = globalNames.at(i);
		lua::all value = globalValues.at(i);
		if (std::holds_alternative<lua::str>(value))
			lua_pushstring(lua::Ls.at(Li), std::get<lua::str>(value).c_str());
		else if (std::holds_alternative<lua::integer>(value))
			lua_pushinteger(lua::Ls.at(Li), std::get<lua::integer>(value));
		else if (std::holds_alternative<lua::num>(value))
			lua_pushnumber(lua::Ls.at(Li), std::get<lua::num>(value));
		else if (std::holds_alternative<lua::boolean>(value))
			lua_pushboolean(lua::Ls.at(Li), std::get<lua::boolean>(value));
		lua_setglobal(lua::Ls.at(Li), name.c_str());
	}
	if (luaL_loadfile(lua::Ls.at(Li), file.c_str()) ||
		lua_pcall(lua::Ls.at(Li), 0, 1, 0)) {
		std::cout << "Could not load '" << file << "':\n"
				  << lua_tostring(lua::Ls.at(Li), -1) << "\n";
		return 0;
	}
	return 1;
}
void runString(lua::str string) {
	for (u64 i = 0; i < globalNames.size(); i++) {
		lua::str name = globalNames.at(i);
		lua::all value = globalValues.at(i);
		if (std::holds_alternative<lua::str>(value))
			lua_pushstring(lua::Ls.at(Li), std::get<lua::str>(value).c_str());
		else if (std::holds_alternative<lua::integer>(value))
			lua_pushinteger(lua::Ls.at(Li), std::get<lua::integer>(value));
		else if (std::holds_alternative<lua::num>(value))
			lua_pushnumber(lua::Ls.at(Li), std::get<lua::num>(value));
		else if (std::holds_alternative<lua::boolean>(value))
			lua_pushboolean(lua::Ls.at(Li), std::get<lua::boolean>(value));
		lua_setglobal(lua::Ls.at(Li), name.c_str());
	}
	if (luaL_loadstring(lua::Ls.at(Li), string.c_str()) ||
		lua_pcall(lua::Ls.at(Li), 0, 1, 0)) {
		std::cout << "Could not run '" << string << "':\n"
				  << lua_tostring(lua::Ls.at(Li), -1) << "\n";
		lua::end(1);
	}
}
void close() {
	lua_close(lua::Ls.at(Li));
	lua::Ls.erase(lua::Ls.begin() + Li);
}
void end(lua::integer code = 0) {
	lua::close();
	exit(code);
}

// USEFUL FUNCTIONS
lua::integer tointeger(lua::integer idx) {
	return lua_tointeger(lua::Ls.at(Li), idx);
}
lua::boolean toboolean(lua::integer idx) {
	return lua_toboolean(lua::Ls.at(Li), idx);
}
lua::num tonumber(lua::integer idx) {
	return lua_tonumber(lua::Ls.at(Li), idx);
}
lua::str tostring(lua::integer idx) {
	return lua_tostring(lua::Ls.at(Li), idx);
}
lua::boolean isstring(lua::integer idx) {
	return lua_isstring(lua::Ls.at(Li), idx);
}
lua::boolean isnumber(lua::integer idx) {
	return lua_isnumber(lua::Ls.at(Li), idx);
}
lua::boolean isboolean(lua::integer idx) {
	return lua_isboolean(lua::Ls.at(Li), idx);
}
lua::boolean isinteger(lua::integer idx) {
	return lua_isinteger(lua::Ls.at(Li), idx);
}
void pop(lua::integer n) { lua_pop(lua::Ls.at(Li), n); }

// ARRAY AND TABLE
lua::integer getlen(lua::integer idx) {
	lua_len(lua::Ls.at(Li), idx);
	lua::integer len = lua::tointeger();
	lua::pop();
	return len;
}
void getfield(lua::str field, lua::integer idx) {
	lua_getfield(lua::Ls.at(Li), idx, field.c_str());
}

lua::multi geti(lua::integer pos, lua::integer idx) {
	lua_geti(lua::Ls.at(Li), idx, pos);
	return {lua::tointeger(), lua::tonumber(), lua::tostring(), lua::toboolean()};
}
void seti(lua::integer pos, lua::integer idx) {
	lua_seti(lua::Ls.at(Li), idx, pos);
}

// RAW
lua::multi r_geti(lua::integer pos, lua::integer idx) {
	lua_rawgeti(lua::Ls.at(Li), idx, pos);
	return {lua::tointeger(), lua::tonumber(), lua::tostring(), lua::toboolean()};
}
void r_seti(lua::integer pos, lua::integer idx) {
	lua_rawseti(lua::Ls.at(Li), idx, pos);
}

};	// namespace lua
