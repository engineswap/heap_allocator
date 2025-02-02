A basic "first fit" heap allocator 

The heap is broken into chunks, each chunk has some metadata put before the start of it.

It uses an *implicit free list* to work. So the metadata before the chunk is all it uses to work.

It supports;
- heap_alloc (similar to glibc's malloc)
- heap_free (similar to glibc's free)

It does splitting and coalesing, and uses a first fit policy for heap_alloc.

It has a main.cpp you can play with, and a tests.cpp to run tests. 

To run simply:
``make main``
``./main``

