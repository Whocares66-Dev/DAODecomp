#include "IdMap.h"
#include "ECMemory/StringAllocator.h"

// These string operations are called out of line in the executable.

template __declspec(noinline) std::
    basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string(
        const std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> > &);
template <> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::~basic_string();

#include "ECBase/ECString.h"

// The constructors instantiate different string allocator types.
template <class T, class K> IdMap<T, K>::IdMap(T value) : unk28(0), defaultValue(value)
{
}

// FUNCTION: 0x00506BD0 IdMap<ECBase::ECString, unsigned int>::IdMap
template IdMap<ECBase::ECString, unsigned int>::IdMap(ECBase::ECString);

// FUNCTION: 0x005CB2D0
template <> IdMap<ECBase::PoolString, int>::IdMap(ECBase::PoolString value) : unk28(0), defaultValue(value)
{
}

// FUNCTION: 0x005CB360
template <> unsigned char IdMap<ECBase::PoolString, int>::Insert(int *key, const ECBase::PoolString &name)
{
    return map.insert(std::pair<const int, ECBase::PoolString>(*key, name)).second;
}
