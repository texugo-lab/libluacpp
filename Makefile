luacpp.o: src/lua.cpp src/lualib.hpp
	git submodule update --init
	make -C lua
	$(CXX) src/lua.cpp -c -o src/luacpp.o
	ld -r -o luacpp.o src/luacpp.o $(filter-out lua/lua.o, $(wildcard lua/*.o))
