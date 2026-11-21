#include <list>
#include <intrin.h>
#include <EC/WDObject.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace stdext {
template<class K, class V> class hash_map {
public:
    struct Pair { K first; V second; };
    int unk0;
    std::list<Pair> _List;
    void clear();
};
}
class WorldDatabase : public stdext::hash_map<unsigned int, EC::WDObject*> {
public:
    void DeleteAllObjects();
};
// FUNCTION: 0x004D66A0
void WorldDatabase::DeleteAllObjects() {
    std::list<Pair>::iterator it = _List.begin();
    it._Mycont = reinterpret_cast<std::_Container_base*>(reinterpret_cast<char*>(this) + 4);
    for (; it != _List.end(); ++it) {
        delete it->second;
    }
    clear();
}
