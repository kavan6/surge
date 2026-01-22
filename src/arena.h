#ifndef ARENA_H
#define ARENA_H

#include <malloc.h>
#include <cstddef>

class ArenaAllocator {
public:
    inline explicit ArenaAllocator(size_t bytes) : size(bytes) 
    {
        buffer = static_cast<std::byte*>(malloc(size));
        offset = buffer;
    }

    template<typename T>
    T* alloc();

    inline ArenaAllocator(const ArenaAllocator& other) = delete;

    inline ArenaAllocator operator=(const ArenaAllocator& other) = delete;

    inline ~ArenaAllocator()
    {
        free(buffer);
    }

private:
    size_t size;
    std::byte* buffer;
    void* offset;
};

#endif