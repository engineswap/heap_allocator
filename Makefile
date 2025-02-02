main: main.cpp heap_allocator.cpp
	g++ -std=c++20 -Wno-deprecated-declarations main.cpp heap_allocator.cpp -o main

tests: tests.cpp heap_allocator.cpp
	g++ -std=c++20 -Wno-deprecated-declarations tests.cpp heap_allocator.cpp -o tests 

