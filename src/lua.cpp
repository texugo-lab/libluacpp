#include <filesystem>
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

std::string message(std::string str, int code = 31) {
	return "[0;" + std::to_string(code) + "m[LIB  LUA]:[0m " + str;
}

int run(lua::str file, int expectedreturn) {
	if (!std::filesystem::exists(file)) {
		std::cout << lua::message("File was not found: '" + file + "'\n");
		return 0;
	}
	for (u64 i = 0; i < globals.size(); i++) {
		auto [name, value] = globals.at(i);
		if (std::holds_alternative<lua::str>(value))
			lua_pushstring(lua::L, std::get<lua::str>(value).c_str());
		else if (std::holds_alternative<lua::inte>(value))
			lua_pushinteger(lua::L, std::get<lua::inte>(value));
		else if (std::holds_alternative<lua::num>(value))
			lua_pushnumber(lua::L, std::get<lua::num>(value));
		else if (std::holds_alternative<lua::boolean>(value))
			lua_pushboolean(lua::L, std::get<lua::boolean>(value));
		lua_setglobal(lua::L, name.c_str());
	}
	globals.clear();
	if (luaL_loadfile(lua::L, file.c_str()) ||
		lua_pcall(lua::L, 0, expectedreturn, 0)) {
		std::cout << message("Could not load '" + file + "':\n")
				  << lua_tostring(lua::L, -1) << "\n";
		return 0;
	}
	return 1;
}
void runString(lua::str string, int expectedreturn) {
	for (u64 i = 0; i < globals.size(); i++) {
		auto [name, value] = globals.at(i);
		if (std::holds_alternative<lua::str>(value))
			lua_pushstring(lua::L, std::get<lua::str>(value).c_str());
		else if (std::holds_alternative<lua::inte>(value))
			lua_pushinteger(lua::L, std::get<lua::inte>(value));
		else if (std::holds_alternative<lua::num>(value))
			lua_pushnumber(lua::L, std::get<lua::num>(value));
		else if (std::holds_alternative<lua::boolean>(value))
			lua_pushboolean(lua::L, std::get<lua::boolean>(value));
		lua_setglobal(lua::L, name.c_str());
	}
	globals.clear();
	if (luaL_loadstring(lua::L, string.c_str()) ||
		lua_pcall(lua::L, 0, expectedreturn, 0)) {
		std::cout << message("Could not run '" + string + "':\n")
				  << lua_tostring(lua::L, -1) << "\n";
		lua::end(1);
	}
}
void close() {
	lua_close(lua::L);
	globals.clear();
	lua::pop(lua_gettop(lua::L) - 1);
}
void end(lua::inte code = 0) {
	lua::close();
	exit(code);
}

// USEFUL FUNCTIONS
lua::inte								   tointeger(lua::inte idx) { return lua_tointeger(lua::L, idx); }
lua::boolean							   toboolean(lua::inte idx) { return lua_toboolean(lua::L, idx) == 1; }
lua::num								   tonumber(lua::inte idx) { return lua_tonumber(lua::L, idx); }
lua::str								   tostring(lua::inte idx) { return std::string(lua_tostring(lua::L, idx)); }
std::vector<std::pair<lua::all, lua::str>> toarray(lua::inte idx) {
	std::vector<std::pair<lua::all, lua::str>> array;

	if (lua::type() != "table") {
		std::cerr << lua::message("Index is not a table\n");
		return {};
	}
	lua::inte len = lua::getlen();
	for (int i = 0; i < len; i++) {
		lua_rawgeti(lua::L, -1, i + 1);
		lua::str type = lua::type();
		lua::pop();
		array.push_back({lua::r_geti(i + 1).value(), type});
	}

	return array;
}
lua::boolean isstring(lua::inte idx) { return lua_isstring(lua::L, idx) == 1; }
lua::boolean isnumber(lua::inte idx) { return lua_isnumber(lua::L, idx) == 1; }
lua::boolean isboolean(lua::inte idx) { return lua_isboolean(lua::L, idx) == 1; }
lua::boolean isinteger(lua::inte idx) { return lua_isinteger(lua::L, idx) == 1; }
lua::boolean isnoneornil(lua::inte idx) { return lua_isnoneornil(lua::L, idx) == 1; }
lua::boolean isnil(lua::inte idx) { return lua_isnil(lua::L, idx) == 1; }
lua::boolean isnone(lua::inte idx) { return lua_isnone(lua::L, idx) == 1; }
void		 pop(lua::inte n) { lua_pop(lua::L, n); }
std::string	 type(lua::inte idx) { return std::string(lua_typename(lua::L, lua_type(lua::L, idx))); }

// ARRAY AND TABLE
lua::inte getlen(lua::inte idx) {
	lua_len(lua::L, idx);
	lua::inte len = lua::tointeger();
	lua::pop();
	return len;
}
void getfield(lua::str field, lua::inte idx) {
	lua_getfield(lua::L, idx, field.c_str());
}

// -------------- NORMAL --------------
std::optional<lua::all> geti(lua::inte pos, lua::inte idx) {
	lua_geti(lua::L, idx, pos);
	lua::all value = {};
	if (lua::isinteger()) value = lua::tointeger();
	if (lua::isnumber()) value = lua::tonumber();
	if (lua::isstring()) value = lua::tostring();
	if (lua::isboolean()) value = lua::toboolean();
	lua::pop();
	return value;
}
void seti(lua::inte pos, lua::inte idx) { lua_seti(lua::L, idx, pos); }

// --------------  RAW   --------------
std::optional<lua::all> r_geti(lua::inte pos, lua::inte idx) {
	lua_rawgeti(lua::L, idx, pos);
	lua::all value = {};
	if (lua::isinteger()) value = lua::tointeger();
	if (lua::isnumber()) value = lua::tonumber();
	if (lua::isstring()) value = lua::tostring();
	if (lua::isboolean()) value = lua::toboolean();
	lua::pop();
	return value;
}
void r_seti(lua::inte pos, lua::inte idx) { lua_rawseti(lua::L, idx, pos); }

};	// namespace lua
