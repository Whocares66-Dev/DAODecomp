#pragma once
// IdMap<T, K>: ECBase::ECHashMap<K, T>, an integer-keyed hash map with a name value (the table at +0, the default
// key at +0x28, the default value at +0x2C). Its constructor (0x005CB2D0, 0x00506BD0) is ECHashMap's by-value default
// constructor, as NameValueMap's 0x00489200 (the table, the zeroed key, the value copied), its Insert 0x005CB360 has
// the body of 0x00412E20 (the <ECString, unsigned int> one, SmartData's member names), and GdaTables::GetAnimName
// 0x005CB720 reads it through ECHashMap::Find (0x004DF9D0). The destructor is the implicit one, out of line
// (0x00506970). The members declared here carry the address library's IdMap names until it names them on ECHashMap.
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include <hash_map>
#include <string>

template <class T, class K = int> class IdMap : public ECBase::ECHashMap<K, T>
{
  public:
    typedef ECBase::ECHashMap<K, T> HashMap;
    typedef typename HashMap::Base Map;
    typedef typename HashMap::Cursor Cursor;
    bool Contains(const K &id); // 0x005CAA60 (<ECString, int>): `!empty() && find != end`
    IdMap(T value = T());
    unsigned char Insert(K *key, const T &name);
};

template <class T, class K> bool IdMap<T, K>::Contains(const K &id)
{
    return !this->empty() && this->find(id) != this->end();
}
