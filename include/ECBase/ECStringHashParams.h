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
        return left.compare(right) < 0;
    }
};

// A resource source's name map (ECResMan::ResourceMap, ECHashMap<ECString*, Resource*>) keys by the string a
// pointer names: its find 0x004CCF00 hashes key->c_str() over key->size() characters with Crc32Wide and orders
// two keys by their characters, as the string-keyed maps do.
template <> class ECHashParams<ECString *>
{
  public:
    enum
    {
        bucket_size = 4,
        min_buckets = 8
    };
    size_t operator()(ECString *const &key) const
    {
        return Crc32Wide(const_cast<wchar_t *>(key->c_str()), key->length());
    }
    bool operator()(ECString *const &left, ECString *const &right) const
    {
        return static_cast<const ECString &>(*left).compare(static_cast<const ECString &>(*right)) < 0;
    }
};
} // namespace ECBase

// The engine's string-keyed stdext::hash_maps (StringMap<T, ECString>, default
// traits) hash with the same function, not hash_compare's scramble: the
// blueprint map's erase 0x0084CF30 masks Crc32Wide's result directly. Their
// traits are an empty class: the tables' constructors (0x005CADD0, 0x0056C4D0)
// copy no comparator byte, where hash_compare<unsigned int>'s (0x00610070) does.
// They are the engine's string traits above.
template <> class stdext::hash_compare<ECBase::ECString, std::less<ECBase::ECString> >
    : public ECBase::ECHashParams<ECBase::ECString>
{
};
