libluacpp.a: src/lua.cpp
	make -C lua
	$(CXX) $^ -c -o src/luacpp.o
	ar rc libluacpp.a src/luacpp.o $(filter-out lua/lua.o, $(wildcard lua/*.o))
	ranlib libluacpp.a
