#include "PCH/CorePCH.h"
#include "ChunkPool.h"

template <> void std::vector<void *>::push_back(void *const &);

template __declspec(noinline) void std::vector<ChunkRecord8 *>::resize(size_type);

template <> std::vector<void *>::size_type std::vector<void *>::size() const;

// FUNCTION: 0x006B3FC0
template <class T> bool ChunkPool<T>::Grow(unsigned int count)
{
    unsigned int n = count > 1 ? count : 1;
    char *chunk = (char *)::operator new(n * sizeof(T));
    if (chunk == 0)
    {
        return false;
    }
    chunks.push_back((void *)chunk);
    unsigned int used = records.size();
    records.resize(used + n);
    for (unsigned int i = 0; i < n; ++i, chunk = (char *)chunk + sizeof(T))
    {
        records[used + i] = (T *)chunk;
    }
    return true;
}

template bool ChunkPool<ChunkRecord8>::Grow(unsigned int count);
