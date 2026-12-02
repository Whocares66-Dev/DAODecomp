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
