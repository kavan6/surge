#include "arena.h"

template<typename T>
T* ArenaAllocator::alloc()
{
    void* oldOffset = offset;
    offset += sizeof(T);
    return offset;
}