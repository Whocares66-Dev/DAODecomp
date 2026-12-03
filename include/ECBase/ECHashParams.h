#pragma once
#include <hash_map>
#include <wchar.h>

unsigned int __cdecl Crc32Wide(void *data, int length);

namespace ECBase
{
// The engine's hash traits: an empty class (copying it copies nothing: the
// _Hash copy constructor 0x0040D6E0 and _Hash::_Copy 0x0040ABF0 copy no
// comparator byte). An integer or pointer key is its own hash: the unsigned-key
// inserts (0x0040D830, 0x005CAE50) mask the key itself, where hash_compare's
// ldiv scramble would divide.
template <class K> class ECHashParams
{
  public:
    enum
    {
        bucket_size = 4,
        min_buckets = 8
    };
    size_t operator()(const K &key) const
    {
        return (size_t)key;
    }
    bool operator()(const K &left, const K &right) const
    {
        return left < right;
    }
};

// An unsigned key hashes to itself and orders as the signed value.
template <> class ECHashParams<unsigned int>
{
  public:
    enum
    {
        bucket_size = 4,
        min_buckets = 8
    };
    size_t operator()(const unsigned int &key) const
    {
        return key;
    }
    bool operator()(const unsigned int &left, const unsigned int &right) const
    {
        return (int)left < (int)right;
    }
};

template <> class ECHashParams<const wchar_t *>
{
  public:
    enum
    {
        bucket_size = 4,
        min_buckets = 8
    };
    size_t operator()(const wchar_t *key) const
    {
        return Crc32Wide(const_cast<wchar_t *>(key), wcslen(key));
    }
    bool operator()(const wchar_t *left, const wchar_t *right) const
    {
        return wcscmp(left, right) < 0;
    }
};
} // namespace ECBase
