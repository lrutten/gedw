all: build/gedw

lsp:
	cmake -S . -G "Unix Makefiles" -B cmake

build: build/gedw

build/gedw:
	mkdir build;cd build;cmake ..;make

run: build/gedw
	build/gedw

gdb: build/gedw
	gdb build/gedw

valgrind: build/gedw
	valgrind -s --leak-check=full --show-leak-kinds=all build/gedw

clean:
	rm -Rvf build


