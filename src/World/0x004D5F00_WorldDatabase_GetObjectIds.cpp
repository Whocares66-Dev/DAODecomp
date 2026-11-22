#include <hash_map>
namespace std {
template<> __forceinline void vector<unsigned>::push_back(const unsigned& value) {
    if (size() < capacity()) _Mylast = _Ufill(_Mylast, 1, value);
    else insert(end(), value);
}
}

void __cdecl _invalid_parameter_noinfo();

#include <EC/WDObject.h>


namespace ECBase {
template<class K, class V>
class ECHashMap : public stdext::hash_map<K,V> {
public:
    struct Position {
        iterator current;
        bool valid;
    };
    __forceinline void First(Position& p) {
        if (empty()) p.valid = false;
        else {
            p.current = begin();
            p.valid = true;
        }
    }
    __forceinline const V& GetValue(const Position& p) const {
        return p.valid ? p.current->second : defaultValue;
    }
    __forceinline void Advance(Position& p) {
        if (p.valid) {
            ++p.current;
            if (p.current == end()) p.valid = false;
        }
    }
    K defaultKey;
    V defaultValue;
};
}

class WorldDatabase : public ECBase::ECHashMap<unsigned,EC::WDObject*> { public:
 bool GetObjectIds(std::vector<unsigned>& outIds);
};
// FUNCTION: 0x004D5F00
bool WorldDatabase::GetObjectIds(std::vector<unsigned>& outIds)
{

    Position it;
    First(it);
    if (it.valid) {
        std::vector<unsigned>* vec = &outIds;

        do {
            EC::WDObject* obj = GetValue(it);
            if(obj) {
                unsigned id = obj->vf18();
                vec->push_back(id);
            }
            Advance(it);
        } while (it.valid);
    }
    return true;
}
