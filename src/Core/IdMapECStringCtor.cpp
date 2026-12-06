#include "IdMap.h"
#include "ECMemory/StringAllocator.h"

template __declspec(noinline) std::
    basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string(
        const std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> > &);
template <> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::~basic_string();

#include "ECBase/ECString.h"
#include "ECBase/ECHashMap.h"

template <class T, class K> IdMap<T, K>::IdMap(T value) : unk28(0), defaultValue(value)
{
}

// FUNCTION: 0x00506BD0 IdMap<ECBase::ECString, unsigned int>::IdMap
template IdMap<ECBase::ECString, unsigned int>::IdMap(ECBase::ECString);

template <>
ECBase::ECHashMap<unsigned int, ECBase::ECString>::ECHashMap(ECBase::ECString value)
    : defaultKey(0), defaultValue(value)
{
}
