#include "ResourceArray.h"

// Clear calls these VC8 vector members out of line in the executable.
template <> std::vector<Resource>::iterator std::vector<Resource>::erase(iterator first, iterator last);
template <> void std::vector<Resource>::_Tidy();
template <> void std::vector<Resource>::resize(size_type count, Resource value);

// FUNCTION: 0x004CC4A0
ResourceArray::Entry *ResourceArray::Copy(Entry *first, Entry *last, Entry *dest)
{
    while (first != last)
    {
        *dest = *first;
        ++first;
        ++dest;
    }
    return dest;
}

// FUNCTION: 0x004CC520
ResourceArray::Entry *ResourceArray::CopyBackward(Entry *first, Entry *last, Entry *dest)
{
    if (first != last)
    {
        do
        {
            --last;
            --dest;
            *dest = *last;
        } while (last != first);
    }
    return dest;
}

// FUNCTION: 0x004CC920
void ResourceArray::Fill(Entry *first, Entry *last, Entry *src)
{
    for (; first != last; ++first)
    {
        *first = *src;
    }
}

#pragma inline_depth(5)
// FUNCTION: 0x004D0C80
void ResourceArray::Clear(bool destroy)
{
    if (destroy)
    {
        vec.erase(vec.begin(), vec.end());
        std::vector<Resource>().swap(vec);
        return;
    }
    if (!vec.empty())
    {
        vec.resize(0);
    }
}

#include <new>

// FUNCTION: 0x004CCDF0
ResourceArray::Entry *ResourceArray::CopyToNew(Entry *first, Entry *last, Entry *dest)
{
    ResourceArray::Entry *start = dest;
    try
    {
        for (; first != last; ++first)
        {
            Entry *cur = dest;
            new (cur) Entry(*first);
            ++dest;
        }
    }
    catch (...)
    {
        while (start != dest)
        {
            start->~Entry();
            ++start;
        }
        throw;
    }
    return dest;
}
