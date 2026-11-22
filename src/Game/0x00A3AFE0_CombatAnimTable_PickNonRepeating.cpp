void __cdecl _invalid_parameter_noinfo();
#include <stdlib.h>

namespace std {
template<class A, class B> struct pair {
    A first; B second;
};
template<class K, class V> struct map {
    V& operator[](const K& key);
};
}

typedef std::pair<unsigned int, unsigned int> RefHandle;


namespace ECBase { template<class T> class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* begin;
    T* end;
    __forceinline unsigned int Size() const { return begin ? (unsigned int)(end - begin) : 0; }
    __forceinline const T& At(unsigned i) const {
        unsigned n = Size();
        if (i < n) {
            if (!begin) _invalid_parameter_noinfo();
            if (i >= (unsigned)(end - begin)) _invalid_parameter_noinfo();
            return begin[i];
        }
        return s_default;
    }

}; }

template<class K, class V> class Map : public std::map<K, V> {
public:
    void* FindValue(K* key);
    V* GetOrDefault(K* key);
};

class CombatAnimTable {
public:
    Map<int, ECBase::ECDynArray<int>*> rowsByKey;                  // +0x00
    int pad[0x50 / 4 - 1];
    Map<unsigned int, RefHandle> attackers;      // +0x50

    unsigned int PickNonRepeating(unsigned int key, unsigned int attackerId);
};

// FUNCTION: 0x00A3AFE0
unsigned int CombatAnimTable::PickNonRepeating(unsigned int key, unsigned int attackerId)
{
    ECBase::ECDynArray<int>* list = *(ECBase::ECDynArray<int>**)rowsByKey.FindValue((int*)&key);
    if (list == 0 || list->Size() < 1)
        return 0;
    Map<unsigned int, RefHandle>* volatile picks = &attackers;
    RefHandle prev = *attackers.GetOrDefault(&attackerId);
    unsigned int prevIndex = prev.first;
    unsigned int prevKey = prev.second;
    unsigned int index = 0;
    unsigned int count = list->Size();
    if (count > 1) {
        if (prevKey == key) {
            unsigned int step = 1;
            if (count > 2)
                step = rand() % (count - 2) + 1;
            index = (prevIndex + step) % count;
        } else {
            index = rand() % count;
            prevKey = key;
        }
        RefHandle& p = (*picks)[attackerId];
        p.first = index;
        p.second = prevKey;
    }
    return list->At(index);
}
