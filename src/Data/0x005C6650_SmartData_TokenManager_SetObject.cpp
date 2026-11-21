void* __cdecl operator_new(unsigned int size);
void __cdecl _invalid_parameter_noinfo();

namespace stdext {
template<class K, class V> struct hash_map {
    struct List;
    struct iterator {
        const List* owner;
        void* node;
        iterator(void* n, const List* o) : node(n), owner(o) {}
        bool operator!=(const iterator& rhs) const {
            if (owner == 0 || owner != rhs.owner) _invalid_parameter_noinfo();
            return node != rhs.node;
        }
    };
    struct List {
        int unk0;
        void* head;
        unsigned size;
        iterator end() { return iterator(head, this); }
    };
    int unk0;
    List list;
    iterator lower_bound(const K& key);
    int count(const K& key) {
        if (list.size != 0) {
            iterator e = list.end();
            iterator i = lower_bound(key);
            if (i != e) return 1;
        }
        return 0;
    }
};
}

namespace ECBase {
template<class K, class V> class ECHashMap {
public:
    void* Find(K* key);
};
}

struct TokenHashMapStub {
    void* GetAddress_0xC();
};

namespace SmartData {
class SmartObject;
template<class T, class P, class S, class N> class Attribute {
public:
    virtual void FindMember();
    virtual ~Attribute();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void SetObject(SmartObject* object);
    int unk4, unk8;
    T value;
    Attribute(void* valuePtr) throw();
};
class PointerMemberLookup;
class InternalStorage;
class ObserverNotification;

class TokenManager {
public:
    int unk0;
    TokenHashMapStub TokenManager_data;
    int pad0[(0xa8 - 8) / 4];
    void SetRoot(unsigned int key, void* attribute);
    void SetObject(unsigned int hash, SmartData::SmartObject* object);
};
}

// FUNCTION: 0x005C6650
void SmartData::TokenManager::SetObject(unsigned int hash, SmartData::SmartObject* object)
{
    if (((stdext::hash_map<unsigned int, int>*)TokenManager_data.GetAddress_0xC())->count(hash)) {
        SmartData::Attribute<SmartData::SmartObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>** root = (SmartData::Attribute<SmartData::SmartObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>**)((ECBase::ECHashMap<unsigned int, int>*)TokenManager_data.GetAddress_0xC())->Find(&hash);
        (*root)->SetObject(object);
        return;
    }
    SetRoot(hash, new SmartData::Attribute<SmartData::SmartObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>(&object));
}
