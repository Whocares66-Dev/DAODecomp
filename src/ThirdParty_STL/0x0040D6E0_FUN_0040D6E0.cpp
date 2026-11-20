namespace std {
template<class T> struct list {
    void* unk0; void* head; int size;
    void* _Buynode();
    list() { head = _Buynode(); size = 0; }
    ~list();
};
template<class T> struct vector {
    void* first; void* last; void* end;
    vector() { first = 0; last = 0; end = 0; }
    ~vector();
};
}
namespace SmartData { class IAttribute; }
namespace ECBase {
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {
    char unk0;
    std::list<int> unk4;
    int unk10;
    std::vector<int> unk14;
    ECHashMap(const ECHashMap& right);
    ECHashMap& operator=(const ECHashMap& right);
};
}
// Copies the hash map after initializing its list and vector.
// FUNCTION: 0x0040D6E0 ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>::ECHashMap
template<> ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>::ECHashMap(const ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>& right)
    : unk4(), unk14() { operator=(right); }
