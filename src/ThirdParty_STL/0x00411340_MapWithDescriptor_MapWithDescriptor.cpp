void __cdecl operator_delete(void* p);
namespace ECBase { struct ECString {}; template<class T> struct ECDynArray {}; }
namespace std {
struct wstring { int pad[7]; ~wstring(); };
template<class K, class V> struct map;
template<class K, class V> struct map_iter {
    map<K,V>* owner; void* node;
    map_iter(map<K,V>* o, void* n) : owner(o), node(n) {}
};
template<class K, class V> struct map {
    int unk0; void* head; int size; int unkC;
    map_iter<K,V> erase(map_iter<K,V> first, map_iter<K,V> last);
    ~map() {
        erase(map_iter<K,V>(this, *(void**)head), map_iter<K,V>(this, head));
        operator_delete(head); head = 0; size = 0;
    }
};
}
class LocString { public: bool resolved; int unk4; std::wstring text; bool unk24, unk25, unk26; ~LocString() {} };
class MapWithDescriptor : public std::map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > {
public: LocString descriptor; ~MapWithDescriptor();
};
// FUNCTION: 0x00411340
MapWithDescriptor::~MapWithDescriptor() {}
