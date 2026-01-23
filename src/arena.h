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

    template<typename T, typename... Args>
    T* allocate(Args&&... args)
    {
        std::size_t alignment { alignof(T) };
        std::size_t size { sizeof(T) };

        void* pointer { _buffer + _offset };
        std::size_t space { _capacity - _offset };
        
        if (std::align(alignment, size, pointer, space) == nullptr)
        {
            throw std::bad_alloc();
        }

        _offset = static_cast<std::byte*>(pointer) - _buffer + size;

        return new (pointer) T(std::forward<Args>(args)...);
    }

    void reset()
    {
        _offset = 0;  
    }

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