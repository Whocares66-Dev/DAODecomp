namespace std {
class wstring { public: ~wstring(); int pad0[7]; };
}
void operator delete(void*);
void _invalid_parameter_noinfo();
namespace stdext {
template<class K, class V> class hash_map {
public:
    struct Node { int unk0; Node* next4; K key; V value; };
    struct Pair { Node* first; Node* second; };
    int unk0;
    Node* head4;
    Node* last8;
    int count;
    __forceinline Pair end() { Pair r = {(Node*)&head4,last8}; return r; }
    static __forceinline bool Different(Node* first, Node* const& second, const Pair& other) {
        if (first == 0 || first != other.first) _invalid_parameter_noinfo();
        return second != other.second;
    }
    Pair lower_bound(const K& key);
    void FUN_004DF760(Pair* out, Node* first, Node* last);
};
}
class Physics {
public:
    class Record { public: int pad0[15]; std::wstring name; };
    typedef stdext::hash_map<unsigned int, Record*> Map;
    Map materials;
    void EraseAndDeleteMaterialRecord(const unsigned int& key);
};
// FUNCTION: 0x008232A0
void Physics::EraseAndDeleteMaterialRecord(const unsigned int& key)
{
    if (materials.count != 0) {
        Map::Pair r = materials.lower_bound(key);
        Map::Node* first = *(Map::Node* volatile*)&r.first;
        if (Map::Different(first, r.second, materials.end())) {
            Map::Node* second = r.second;
            if (first == 0) _invalid_parameter_noinfo();
            if (second == first->next4) _invalid_parameter_noinfo();
            Record* p = second->value;
            materials.FUN_004DF760(&r, first, second);
            if (p != 0) {
                p->name.~wstring();
                operator delete(p);
            }
        }
    }
}
