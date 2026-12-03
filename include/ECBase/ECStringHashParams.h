#pragma once
// The hash traits of the engine's string-keyed hash maps: the string's
// characters through Crc32Wide, as for ECHashParams<const wchar_t*>. The XML
// attribute map's lower_bound (0x00A28B50, a hash_map<ECString, ECString>)
// hashes its key with Crc32Wide 0x004CA9A0.
// No comparator object (an empty class): ModelPlacementOverrides' constructor
// 0x0054E770 builds its map's traits in the argument area.
#include "ECBase/ECHashParams.h"
#include "ECBase/ECString.h"

namespace ECBase
{
template <> class ECHashParams<ECString>
{
  public:
    enum
    {
        bucket_size = 4,
        min_buckets = 8
    };
    size_t operator()(const ECString &key) const
    {
        return Crc32Wide(const_cast<wchar_t *>(key.c_str()), key.length());
    }
    bool operator()(const ECString &left, const ECString &right) const
    {
        return left < right;
    }
};
} // namespace ECBase

// The engine's string-keyed stdext::hash_maps (StringMap<T, ECString>, default
// traits) hash with the same function, not hash_compare's scramble: the
// blueprint map's erase 0x0084CF30 masks Crc32Wide's result directly.
// (StringMap.h holds the same definition for the units that do not include this header: one per unit.)
#ifndef DAO_ECSTRING_HASH_COMPARE
#define DAO_ECSTRING_HASH_COMPARE
template <> __forceinline size_t stdext::hash_compare<ECBase::ECString>::operator()(const ECBase::ECString &key) const
{
    return ECBase::ECHashParams<ECBase::ECString>()(key);
}
#endif
