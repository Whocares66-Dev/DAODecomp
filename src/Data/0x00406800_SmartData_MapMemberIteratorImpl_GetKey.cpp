void __cdecl _invalid_parameter_noinfo();

namespace SmartData {

struct KVPair { unsigned int first; int second; };

struct HashNodeStub {
    int pad0[2];
    KVPair val;
};

struct HashTableStub {
    int unk0;
    HashNodeStub* head;
};

struct MapStub {
    char pad0[0x28];
    unsigned int value;
};

struct HashIter {
    HashTableStub* owner;
    HashNodeStub* node;
    __forceinline KVPair& deref() const {
        if (owner == 0) {
            _invalid_parameter_noinfo();
        }
        if (node == owner->head) {
            _invalid_parameter_noinfo();
        }
        return node->val;
    }
    __forceinline KVPair* arrow() const { return &deref(); }
};

class MapMemberIteratorImpl {
public:
    virtual ~MapMemberIteratorImpl();
    MapStub* map;
    HashIter it;
    bool valid;
    unsigned int GetKey();
};

}

// FUNCTION: 0x00406800
unsigned int SmartData::MapMemberIteratorImpl::GetKey()
{
    MapStub* m = map;
    if (valid) {
        KVPair* p = it.arrow();
        unsigned int r = p->first;
        __assume(p != 0);
        return r;
    }
    return m->value;
}
