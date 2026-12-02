#pragma once
#include <hash_map>
#include <wchar.h>

unsigned int __cdecl Crc32Wide(void *data, int length);

namespace ECBase
{
// Copying the parameters copies nothing (<unsigned int>): the _Hash copy
// constructor 0x0040D6E0 and _Hash::_Copy 0x0040ABF0 copy no comparator byte
// (the implicit copies would move hash_compare's comp byte).
template <class K> class ECHashParams : public stdext::hash_compare<K>
{
  public:
    ECHashParams()
    {
    }
    ECHashParams(const ECHashParams &)
    {
    }
    ECHashParams &operator=(const ECHashParams &)
    {
        return *this;
    }
};

// An unsigned key hashes to itself and orders as the signed value.
template <> class ECHashParams<unsigned int> : public stdext::hash_compare<unsigned int>
{
  public:
    ECHashParams()
    {
    }
    ECHashParams(const ECHashParams &)
    {
    }
    ECHashParams &operator=(const ECHashParams &)
    {
        return *this;
    }
    size_t operator()(const unsigned int &key) const
    {
        return key;
    }
    bool operator()(const unsigned int &left, const unsigned int &right) const
    {
        return (int)left < (int)right;
    }
};

template <> class ECHashParams<const wchar_t *> : public stdext::hash_compare<const wchar_t *>
{
  public:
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
