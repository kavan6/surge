#include "arena.h"

template<typename T>
T* ArenaAllocator::allocate()
{
    std::size_t alignment { alignof(T) };
    std::size_t size { sizeof(T) };

    std::byte* currentPointer { _buffer + _offset };
    std::size_t space { _capacity - _offset };
    void* alignedPointer { currentPointer };

    if (std::align(alignment, size, alignedPointer, space) == nullptr)
    {
        throw std::bad_alloc();
    }

    _offset = static_cast<std::byte*>(alignedPointer) - _buffer + size;

    return alignedPointer;
}

void ArenaAllocator::reset()
{
    _offset = 0;
}