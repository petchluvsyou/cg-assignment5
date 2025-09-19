.PHONY: all build clean run

all: build run

build:
	cmake -S . -B build
	cmake --build build

run: build
	if not exist images mkdir images
	build/Debug/raytracing.exe

clean:
	rm -rf build
