#pragma once
#include "ECBase/ECHashParams.h"
namespace ECBase {
template<class K, class V, class P = ECHashParams<K> > class ECHashMap : public stdext::hash_map<K,V,P> {
public:
    ECHashMap(const K& key = K(), const V& value = V()) : defaultKey(key), defaultValue(value) {}
    typedef stdext::hash_map<K, V, P> Base;
    using Base::erase;
    typedef typename Base::iterator Iterator;
    typedef std::pair<Iterator, bool> Cursor;

    void Previous(Cursor* cursor) {
        if (cursor->second) {
            if (cursor->first == Base::begin()) {
                cursor->second = false;
                return;
            }
            --cursor->first;
        }
    }

    Cursor erase(Cursor* cursor);
    // out of line (0x008170B0 for <unsigned int, unsigned int>, the address library's ECHashMap<unsigned int,?>::Find):
    // the found value's address, or the default value's when the key is absent (FlatFile::GetRefAtOffset 0x00A2AEB0)
    V* Find(const K& key);

    __forceinline void Last(Cursor* cursor) {
        cursor->second = false;
        if (!empty()) {
            cursor->first = end();
            cursor->second = true;
        }
        Previous(cursor);
    }

    __forceinline Cursor First() {
        Cursor cursor;
        if (!empty()) {
            cursor.first = begin();
            cursor.second = true;
        }
        return cursor;
    }

    __forceinline const K& GetKey(Cursor& cursor) {
        return cursor.second ? cursor.first->first : defaultKey;
    }

    __forceinline V& GetValue(Cursor& cursor) {
        return cursor.second ? cursor.first->second : defaultValue;
    }

    __forceinline void Next(Cursor& cursor) {
        if (cursor.second) {
            ++cursor.first;
            if (cursor.first == end())
                cursor.second = false;
        }
    }

    K defaultKey;
    V defaultValue;
};

// Find's body is visible to its callers but stays out of line (its own copy per instantiation, e.g. 0x004DF9D0 for
// <unsigned int, TwoDimArrayCache::Entry*>): with only a declaration a caller treats the key it passes as escaped
// and re-reads it from the stack (TwoDimArrayCache::GetEntry 0x004E1140 keeps it in ebp).
template<class K, class V, class P> V* ECHashMap<K, V, P>::Find(const K& key)
{
    if (!this->empty()) {
        typename Base::iterator i = this->lower_bound(key);
        if (i != this->end()) {
            return &i->second;
        }
    }
    return &defaultValue;
}
}
