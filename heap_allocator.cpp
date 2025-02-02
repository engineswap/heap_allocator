#include "heap_allocator.hpp"

void* heap_start = nullptr;

void heap_init(int s){
    if (heap_start==NULL){
        // SBRK some memory
        void* start = sbrk(s);
        heap_start = start;
        heap_chunk* header = (heap_chunk*) start;

        header->size = s - sizeof(heap_chunk);
        header->free = true;
    }
}

// first fit policy
void* heap_alloc(size_t s){
    heap_chunk* cur = (heap_chunk*) heap_start;
    while (cur){
        if ((cur->size >= sizeof(heap_chunk) + s) && (cur->free)){
            // split 
            int needed_space = s + sizeof(heap_chunk);
            cur->size = cur->size - needed_space; 
            heap_chunk* tmp = cur->next;
            // create new chunk at the end of cur chunk
            heap_chunk* new_chunk = (heap_chunk*) ((char*)cur + sizeof(heap_chunk) + cur->size);
            new_chunk->size = s;
            new_chunk->next = tmp;
            new_chunk->free = false;
            new_chunk->prev = cur;
            if (tmp) tmp->prev = new_chunk;
            cur->next = new_chunk;
            return new_chunk+1;
        }else{
            // too small 
            cur = cur->next;
        }
    }
    return nullptr;
}

void print_node(const heap_chunk* h){
    if (h==NULL) {
        cout << "NULL\n";
        return;
    }
    cout << "Heap chunk (" << h->size << " bytes) ";
    cout << h << " free: " << h->free << "\n";
}

void heap_free(void* ptr){
    if (ptr==NULL) return;

    heap_chunk* chunk = (heap_chunk*) ((char*)ptr-sizeof(heap_chunk));

    cout << "Freeing chunk: \n";
    print_node(chunk);

    if (chunk->free) return;
    chunk->free = true;
    
    // coalese with next chunk 
    if (chunk->next && chunk->next->free){
        cout << "Coalesing with next chunk\n";
        chunk->size = chunk->size + sizeof(heap_chunk) + chunk->next->size;
        if (chunk->next->next) chunk->next->next->prev = chunk;
        chunk->next = chunk->next->next;
    }

    // coalese with prev chunk
    if(chunk->prev && chunk->prev->free){
        cout << "coalesing with prev chunk\n";
        chunk->prev->size = chunk->prev->size + sizeof(heap_chunk) + chunk->size;
        if (chunk->prev->prev) chunk->prev = chunk->prev->prev;
        chunk->prev->next = chunk->next;
    }
}

void print_free_list(){
    cout << "Start of heap: " << heap_start << endl;
    heap_chunk* h = (heap_chunk*) heap_start;
    while (h){
        print_node(h);
        h = h->next;
    }
}
