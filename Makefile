libluacpp.a: src/lua.cpp src/lualib.hpp
	git submodule update --init
	make -C lua
	$(CXX) src/lua.cpp -c -o src/luacpp.o
	ar rc libluacpp.a src/luacpp.o $(filter-out lua/lua.o, $(wildcard lua/*.o))
	ranlib libluacpp.a
