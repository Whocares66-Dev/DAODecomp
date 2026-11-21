#include "EC/RoomBounds.h"  // verified class header (tools/adopt.py)
namespace EC {

}

namespace std {
template<class K, class V> struct map {
    int unk0;
    int unk4;
    void* find(void* outIter, int* key);
};
}

struct MapIterResult {
    void* owner;
    int value;
};

void __cdecl _invalid_parameter_noinfo();

class Core {
public:
    int pad0[1];
    int unk4;
    template<class K, class V> void* MapFindValue(int* key);
};

// FUNCTION: 0x005D0B10
template<class K, class V> void* Core::MapFindValue(int* key)
{
    std::map<K, V>* m = (std::map<K, V>*)this;
    MapIterResult tmp;
    MapIterResult* r = (MapIterResult*)m->find(&tmp, key);
    void* owner = r->owner;
    int value = r->value;
    int size = this->unk4;
    if (owner == 0 || owner != (void*)this) {
        _invalid_parameter_noinfo();
    }
    if (value != size) {
        if (owner == 0) {
            _invalid_parameter_noinfo();
        }
        if (value == ((int*)owner)[1]) {
            _invalid_parameter_noinfo();
        }
        return (void*)(value + 0x10);
    }
    return (void*)((char*)this + 0x10);
}

template void* Core::MapFindValue<int, EC::RoomBounds>(int*);
