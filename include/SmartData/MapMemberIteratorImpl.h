#pragma once

#include <xutility>
#include "SmartData/MemberIteratorImpl.h"
#include "ECBase/ECHashMap.h"

namespace ECBase {
template<class T> class ECList {
public:
    void Advance(int* pos);
};
}

namespace SmartData {
class IAttribute;
struct MapMemberPair {
    unsigned int first;
    IAttribute* second;
};
struct MapMemberNode {
    void* next;
    void* previous;
    MapMemberPair val;
};
struct MapMemberTable {
    int unk0;
    MapMemberNode* head;
};
struct MapMemberCursor {
    MapMemberTable* owner;
    MapMemberNode* node;
    __forceinline MapMemberPair& deref() const {
        if (owner == 0) _invalid_parameter_noinfo();
        if (node == owner->head) _invalid_parameter_noinfo();
        return node->val;
    }
    __forceinline MapMemberPair* arrow() const { return &deref(); }
};
template<class T>
class MapMemberIteratorImpl : public MemberIteratorImpl {
public:
    MapMemberIteratorImpl() {}
    virtual void MoveNext();
    virtual int IsValid() { return valid; }
    virtual unsigned int GetKey();
    virtual void* GetValue();
    T* map;                          // +0x04
    MapMemberCursor it;               // +0x08
    bool valid;                      // +0x10
};
}


