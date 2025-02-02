#pragma once
#include <iostream>
#include <unistd.h>

using std::cout;
using std::endl;

struct heap_chunk {
    size_t size;
    heap_chunk *next;
    heap_chunk *prev;
    bool free;
    heap_chunk(size_t s, bool a, heap_chunk* n = nullptr, heap_chunk* p = nullptr);
};

extern void* heap_start;

void heap_init(int s);
void* heap_alloc(size_t s);
void heap_free(void* ptr);
void print_free_list();
void print_node();
