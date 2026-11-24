#include "Resources.h"
namespace std { template<class T> struct less {}; template<class T> struct allocator { allocator() {} }; }
struct Elem36;
namespace std {
template<class T> struct list {
    void* unk0; void* head; int size;
    void* _Buyheadnode();
    list() : head(_Buyheadnode()), size(0) {}
    ~list();
};
}
namespace EC { namespace Cutscene {
struct ListCursor { void* list; void* node; };
struct Member10 { int pad[4]; void FUN_006AFE40(int, ListCursor*); };
} }
namespace stdext {
template<class K, class P = std::less<K> > struct hash_compare { hash_compare() {} };
template<class K, class V> struct hash_map {
    typedef hash_compare<K> key_compare;
    typedef std::allocator<V> allocator_type;
    __declspec(noinline) hash_map(const key_compare&, const allocator_type&);
    ~hash_map();
    int unk0; std::list<Elem36> unk4; EC::Cutscene::Member10 unk10; int unk20; int unk24;
};
}
namespace CCCreature {
class SoundSetData {
public:
    SoundSetData(Resources unused);
    stdext::hash_map<ECBase::ECString, Resources> map;
    ECBase::ECString name;
    Resources res;
};
}
template<class K, class V> __declspec(noinline) stdext::hash_map<K,V>::hash_map(const key_compare&, const allocator_type&) { EC::Cutscene::ListCursor c; c.node = unk4.head; c.list = &unk4; unk10.FUN_006AFE40(9, &c); unk20 = 1; unk24 = 1; }
// FUNCTION: 0x006B9B30
CCCreature::SoundSetData::SoundSetData(Resources unused)
    : map(stdext::hash_compare<ECBase::ECString>(), std::allocator<Resources>()), name(), res(unused)
{}


