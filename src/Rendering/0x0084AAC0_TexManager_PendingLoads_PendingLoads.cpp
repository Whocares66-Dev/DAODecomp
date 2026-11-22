#include <hash_map>
#include <string>
#include <intrin.h>
#include <new>
#define std PoolStd
#include "TexManager/TextureLoadTaskPool.h"
#undef std

typedef stdext::hash_map<std::wstring, void*> PendingLoadMap;
template<> void std::list<PendingLoadMap::value_type>::clear();
template<> void std::vector<PendingLoadMap::_Myvec_value_type>::_Assign_n(size_type, const PendingLoadMap::_Myvec_value_type&);

class StringMap {
public:
    PendingLoadMap map;
    std::wstring name;
    void* defaultValue;

    ~StringMap();

    struct Position {
        PendingLoadMap::iterator current;
        bool valid;
        Position() : valid(false) {}
    };

    __forceinline void first(Position& pos) {
        if (map.empty()) {
            pos.valid = false;
            return;
        }
        pos.current = map.begin();
        pos.valid = true;
    }

    __forceinline void next(Position& pos) {
        if (pos.valid) {
            ++pos.current;
            if (pos.current == map.end())
                pos.valid = false;
        }
    }

    __forceinline void* const& GetValueOrDefault(const Position& pos) const {
        if (pos.valid) return pos.current->second;
        return defaultValue;
    }
};

namespace TexManager {
class PendingLoads : public StringMap {
public:
    ~PendingLoads();
    TextureLoadTaskPool pool;
};
}

// FUNCTION: 0x0084AAC0
TexManager::PendingLoads::~PendingLoads()
{
    Position pos;
    first(pos);
    while (pos.valid) {
        void* task = GetValueOrDefault(pos);
        pool.Free(&task);
        next(pos);
    }
    map.clear();
}
