#ifndef FLTCC_LUA
#define FLTCC_LUA

#include <cstdint>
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
typedef int															 integer;
typedef std::string													 str;
typedef double														 num;
typedef bool														 boolean;
typedef lua_State													 State;
typedef lua_CFunction												 func;
typedef std::tuple<lua::integer, lua::num, lua::str, lua::boolean>	 multi;
typedef std::variant<lua::integer, lua::num, lua::str, lua::boolean> all;

// Set a new global variable (run before calling 'run()')
void setGlobal(lua::str name, lua::all value);
// Initializes a new Lua State
lua::integer newstate();
// Initializes all globals and runs a file
int run(lua::str file);
// Initializes all globals and runs a string
void runString(lua::str string);
// Pops n amount of items off the stack
void pop(lua::integer n = 1);
// Closes the global Lua State
void close();
// Closes the global Lua State and exits with the determined exit code
void end(lua::integer code);
// Returns the integer version of the last item on the stack
lua::integer tointeger(lua::integer idx = -1);
// Returns the boolean version of the last item on the stack
lua::boolean toboolean(lua::integer idx = -1);
// Returns the number(double) version of the last item on the stack
lua::num tonumber(lua::integer idx = -1);
// Returns the string version of the last item on the stack
lua::str tostring(lua::integer idx = -1);
// Checks if the last item on the stack is a string
lua::boolean isstring(lua::integer idx = -1);
// Checks if the last item on the stack is a number
lua::boolean isnumber(lua::integer idx = -1);
// Checks if the last item on the stack is a boolean
lua::boolean isboolean(lua::integer idx = -1);
// Checks if the last item on the stack is an integer
lua::boolean isinteger(lua::integer idx = -1);
// Returns the length of the array on the stack
lua::integer getlen(lua::integer idx = -1);
// Pushes the Field from the array on the stack
void getfield(lua::str, lua::integer idx = -1);
// Returns the item on the index 'pos' in the array on the stack
lua::multi geti(lua::integer pos, lua::integer idx = -1);
// Sets the item on the index 'pos' in the array on the stack
void seti(lua::integer pos, lua::integer idx = -1);
// Returns the item on the index 'pos' in the array on the stack (RAW)
lua::multi r_geti(lua::integer pos, lua::integer idx = -1);
// Sets the item on the index 'pos' in the array on the stack (RAW)
void r_seti(lua::integer pos, lua::integer idx = -1);

// VARIABLES

// Vector of globals' names
inline std::vector<lua::str> globalNames;
// Vector of globals' values
inline std::vector<lua::all> globalValues;
// Global Lua States
inline std::vector<lua::State*> Ls;
// Global index of the current Lua State
inline lua::integer Li;

}  // namespace lua

#endif
