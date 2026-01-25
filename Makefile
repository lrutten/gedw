all: build/gedw

lsp:
	cmake -S . -G "Unix Makefiles" -B cmake

build: build/gedw

build/gedw:
	mkdir build;cd build;cmake ..;make
	#mkdir build;cd build;cmake .. -G Ninja;ninja

run: build/gedw
	build/gedw

debug: build/gedw
	/usr/bin/gdb build/gedw

valgrind: build/gedw
	valgrind -s --leak-check=full --show-leak-kinds=all build/gedw

clean:
	rm -Rvf build


