#include "heap_allocator.hpp"
#include <cassert>

void test_heap_alloc() {
    cout << "Running test_heap_alloc..." << endl;
    heap_init(4096);
    
    void* p1 = heap_alloc(100);
    void* p2 = heap_alloc(200);
    void* p3 = heap_alloc(300);
    
    assert(p1 != nullptr && "heap_alloc(100) returned nullptr");
    assert(p2 != nullptr && "heap_alloc(200) returned nullptr");
    assert(p3 != nullptr && "heap_alloc(300) returned nullptr");
    
    print_free_list();
    cout << "test_heap_alloc passed.\n" << endl;
}

void test_heap_free_single() {
    cout << "Running test_heap_free_single..." << endl;
    heap_init(4096);
    void* p1 = heap_alloc(100);
    heap_free(p1);
    
    heap_chunk* h = (heap_chunk*) heap_start;
    assert(h->free && "Freed chunk is not marked free");
    assert(h->size >= 100 && "Freed chunk size is incorrect");
    
    print_free_list();
    cout << "test_heap_free_single passed.\n" << endl;
}

void test_heap_free_coalesce_prev() {
    cout << "Running test_heap_free_coalesce_prev..." << endl;
    heap_init(4096);
    void* p1 = heap_alloc(100);
    void* p2 = heap_alloc(100);
    heap_free(p1);
    heap_free(p2);
    
    heap_chunk* h = (heap_chunk*) heap_start;
    assert(h->free && "Coalesced chunk is not free");
    assert(h->size >= 200 && "Coalesced chunk size incorrect");
    
    print_free_list();
    cout << "test_heap_free_coalesce_prev passed.\n" << endl;
}

void test_heap_free_coalesce_next() {
    cout << "Running test_heap_free_coalesce_next..." << endl;
    heap_init(4096);
    void* p1 = heap_alloc(100);
    void* p2 = heap_alloc(100);
    heap_free(p2);
    heap_free(p1);
    
    heap_chunk* h = (heap_chunk*) heap_start;
    assert(h->free && "Coalesced chunk is not free");
    assert(h->size >= 200 && "Coalesced chunk size incorrect");
    
    print_free_list();
    cout << "test_heap_free_coalesce_next passed.\n" << endl;
}

void test_heap_free_coalesce_both() {
    cout << "Running test_heap_free_coalesce_both..." << endl;
    heap_init(4096);
    void* p1 = heap_alloc(100);
    void* p2 = heap_alloc(100);
    void* p3 = heap_alloc(100);
    
    heap_free(p1);
    heap_free(p3);
    heap_free(p2);
    
    heap_chunk* h = (heap_chunk*) heap_start;
    assert(h->free && "Coalesced chunk is not free");
    assert(h->size >= 300 && "Coalesced chunk size incorrect");
    
    print_free_list();
    cout << "test_heap_free_coalesce_both passed.\n" << endl;
}

int main() {
    test_heap_alloc();
    test_heap_free_single();
    test_heap_free_coalesce_prev();
    test_heap_free_coalesce_next();
    test_heap_free_coalesce_both();
    cout << "All tests passed!" << endl;
    return 0;
}

