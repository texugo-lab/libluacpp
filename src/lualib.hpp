#ifndef FLTCC_LUA
#define FLTCC_LUA

#include <cstdint>
#include <optional>
#include <string>
#include <tuple>
#include <variant>
#include <vector>

extern "C" {
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
}

typedef int8_t	 i8;
typedef int16_t	 i16;
typedef int32_t	 i32;
typedef int64_t	 i64;
typedef uint8_t	 u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

namespace lua {

typedef enum type {
	none = LUA_TNONE,
	nil = LUA_TNIL,
	lightdata = LUA_TLIGHTUSERDATA,
	number = LUA_TNUMBER,
	string = LUA_TSTRING,
	table = LUA_TTABLE,
	function = LUA_TFUNCTION,
	userdata = LUA_TUSERDATA,
	thread = LUA_TTHREAD,
} types;
typedef lua_Integer												  inte;
typedef std::string												  str;
typedef lua_Number												  num;
typedef bool													  boolean;
typedef lua_State												  State;
typedef lua_CFunction											  func;
typedef std::tuple<lua::inte, lua::num, lua::str, lua::boolean>	  multi;
typedef std::variant<lua::inte, lua::num, lua::str, lua::boolean> all;

// Functions

// Set a new global variable (run before calling 'run()' or 'runstring()')
void setGlobal(lua::str name, lua::all value);
// Initializes a new Lua State
lua::State* newstate();
// Initializes all globals and runs a file
int run(lua::str file, int expectedreturn = 0);
// Initializes all globals and runs a string
void runstring(lua::str string, int expectedreturn = 0);
// Pops n amount of items off the stack
void pop(lua::inte n = 1);
// Closes the global Lua State
void close();
// Closes the global Lua State and exits with the determined exit code
void end(lua::inte code);
// Returns the integer version of the last item on the stack
lua::inte tointeger(lua::inte idx = -1);
// Returns the boolean version of the last item on the stack
lua::boolean toboolean(lua::inte idx = -1);
// Returns the number(double) version of the last item on the stack
lua::num tonumber(lua::inte idx = -1);
// Returns the string version of the last item on the stack
lua::str tostring(lua::inte idx = -1);
// Returns the vector(pair with a optional name(1o) and the value(2o)) version of the last item on the stack
std::vector<std::pair<lua::all, lua::types>> toarray(lua::inte idx = -1);
// Checks if the last item on the stack is a string
lua::boolean isstring(lua::inte idx = -1);
// Checks if the last item on the stack is a number
lua::boolean isnumber(lua::inte idx = -1);
// Checks if the last item on the stack is a boolean
lua::boolean isboolean(lua::inte idx = -1);
// Checks if the last item on the stack is an integer
lua::boolean isinteger(lua::inte idx = -1);
// Checks if the last item on the stack is none
lua::boolean isnoneornil(lua::inte idx = -1);
// Checks if the last item on the stack is nil
lua::boolean isnil(lua::inte idx = -1);
// Checks if the last item on the stack is nil or none
lua::boolean isnone(lua::inte idx = -1);
// Returns the length of the array on the stack
lua::inte getlen(lua::inte idx = -1);
// Pushes the Field from the array on the stack
void getfield(lua::str, lua::inte idx = -1);
// Returns the item on the index 'pos' in the array on the stack
std::optional<lua::all> geti(lua::inte pos, lua::inte idx = -1);
// Sets the item on the index 'pos' in the array on the stack
void seti(lua::inte pos, lua::inte idx = -1);
// Returns the item on the index 'pos' in the array on the stack (RAW)
std::optional<lua::all> raw_geti(lua::inte pos, lua::inte idx = -1);
// Sets the item on the index 'pos' in the array on the stack (RAW)
void raw_seti(lua::inte pos, lua::inte idx = -1);
// Returns the type of the last item on the stack
lua::types type(lua::inte idx = -1);
// Returns the name of the given type
std::string gettypename(lua::types type);

// VARIABLES

// Vector of globals variables to be initialized
inline std::vector<std::tuple<lua::str, lua::all>> globals;
// Global Lua State
inline lua::State* L;

}  // namespace lua

#endif
