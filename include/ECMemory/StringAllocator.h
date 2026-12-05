void __cdecl operator delete(void *) throw();
#pragma once

#include <xmemory>

namespace ECMemory
{
void *__cdecl AllocateInPool(unsigned int bytes, int poolId, const wchar_t *file, int line);

template <class T> class StringAllocator : public std::allocator<T>
{
  public:
    template <class U> struct rebind
    {
        typedef StringAllocator<U> other;
    };

    StringAllocator() throw()
    {
    }
    template <class U> StringAllocator(const StringAllocator<U> &) throw()
    {
    }

    T *allocate(size_t count)
    {
        return static_cast<T *>(AllocateInPool(count * sizeof(T), 1, L"ECSTRINGALLOC", -1));
    }

    T *allocate(size_t count, const void *)
    {
        return allocate(count);
    }

    void deallocate(T *ptr, size_t)
    {
        ::operator delete(ptr);
    }
};

template <class T, class U> inline bool operator==(const StringAllocator<T> &, const StringAllocator<U> &)
{
    return true;
}

template <class T, class U> inline bool operator!=(const StringAllocator<T> &, const StringAllocator<U> &)
{
    return false;
}
} // namespace ECMemory
