#include "heap_allocator.hpp"

int main() {
    cout << "header size: " << sizeof(heap_chunk) << endl;

    heap_init(4096);

    heap_chunk* h = (heap_chunk*) heap_start;

    std::vector<void*> allocated_ptrs;
    allocated_ptrs.push_back(heap_alloc(100));
    allocated_ptrs.push_back(heap_alloc(100));
    
    print_free_list();

    heap_free(allocated_ptrs[0]);
    heap_free(allocated_ptrs[1]);
    
    print_free_list();
}
