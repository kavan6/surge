#ifndef ARENA_H
#define ARENA_H

#include <malloc.h>
#include <cstddef>

class ArenaAllocator {
public:
    inline explicit ArenaAllocator(std::size_t size)
        : _buffer(static_cast<std::byte*>(::operator new (size)))
        , _capacity(size), _offset(0) 
        {}

    template<typename T>
    T* allocate();

    void reset();

    ArenaAllocator(const ArenaAllocator&) = delete;

    ArenaAllocator(ArenaAllocator&&) = delete;

    ~ArenaAllocator()
    {
        ::operator delete(_buffer);
    }

private:
    std::byte* _buffer;
    std::size_t _capacity;
    std::size_t _offset;
};

#endif