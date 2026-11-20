// Destructor of stdext::hash_map: frees its bucket array, clears the node list, and frees the list head.
namespace ECMemory { void operator_delete(void* p); }
struct Elem;
namespace std {
template<class T> struct list {
    void* unk0;
    void* head;
    void clear();
};
}
namespace stdext {
struct ListHolder {
    std::list<Elem> lst;
    __forceinline void Release() {
        lst.clear();
        ECMemory::operator_delete(lst.head);
        lst.head = 0;
    }
};
template<class K, class V> class hash_map {
public:
    int unk0;
    ListHolder unk4;
    void* unkC;
    void* unk10;
    void* unk14;
    void* unk18;
    void* unk1C;
    ~hash_map();
};
}
// FUNCTION: 0x0056A140
stdext::hash_map<int, int>::~hash_map() {
    if (unk14 != 0) ECMemory::operator_delete(unk14);
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk4.Release();
}
