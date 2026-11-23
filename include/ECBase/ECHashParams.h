#pragma once
#include <hash_map>
#include <wchar.h>

unsigned int __cdecl Crc32Wide(void* data, int length);

namespace ECBase {
template<class K> class ECHashParams : public stdext::hash_compare<K> {};

template<> class ECHashParams<const wchar_t*> : public stdext::hash_compare<const wchar_t*> {
public:
    size_t operator()(const wchar_t* key) const {
        return Crc32Wide(const_cast<wchar_t*>(key), wcslen(key));
    }
    bool operator()(const wchar_t* left, const wchar_t* right) const {
        return wcscmp(left, right) < 0;
    }
};
}
