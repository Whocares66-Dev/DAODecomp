#pragma once
#include <windows.h>
void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    char pad[20];
    unsigned size, res;
    wstring(const wchar_t*);
    wstring(const wstring&);
    ~wstring();
    __forceinline unsigned length() const { return size; }
};
template<class A, class B> struct pair {
    __forceinline pair() : first(), second() {}
    A first;
    B second;
};
template<class T> class list {
public:
    struct Node { Node* next; Node* prev; T value; };
    int unk0;
    Node* head;
    unsigned count;
    void clear();
    __forceinline bool empty() const { return count == 0; }
    __forceinline unsigned size() const { return count; }
    struct iterator {
        list* container;
        Node* node;
        __forceinline iterator() : node(0) {}
        __forceinline iterator(list* c, Node* n) : container(c), node(n) {}
        __forceinline T* operator->() const {
            if (container == 0) _invalid_parameter_noinfo();
            if (node == container->head) _invalid_parameter_noinfo();
            return &node->value;
        }
        __forceinline void operator++() {
            if (container == 0) _invalid_parameter_noinfo();
            if (node == container->head) _invalid_parameter_noinfo();
            node = node->next;
        }
        __forceinline bool operator!=(const iterator& other) const {
            if (container != other.container) _invalid_parameter_noinfo();
            return node != other.node;
        }
    };
    __forceinline iterator begin() { return iterator(this, head->next); }
    __forceinline iterator end() { return iterator(this, head); }
};
}
#include "Graphics/IMemoryFootprint.h"

namespace OC3Ent { namespace Face {
void FxFree(void*, unsigned);
class FxWString {
public:
    wchar_t* data;
    int unk4;
    ~FxWString();
    __forceinline const wchar_t* GetData() const { return data; }
};
// These value-return signatures and temporary sizes are proven by 0x0084D4F0.
class FxString {
public:
    void* data;
    unsigned len, size;
    ~FxString() { FxFree(data, len); data = 0; size = 0; len = 0; }
    FxString Substring(unsigned pos, unsigned count);
    FxWString ToWide();
};
class FxName { public: FxString& GetAsString(); };
class FxActor {
public:
    char pad[16];
    char* entries;
    int unk14;
    unsigned count;
    __forceinline FxName* GetBoneName(unsigned index) {
        unsigned offset = index * 0x58;
        offset += (unsigned)entries;
        return (FxName*)(offset + 4);
    }
};
} }

namespace stdext {
template<class K, class V> struct hash_map {
    void find_pair(void* out, void* key);
};
}
struct BoneBuckets {
    int unk0, unk4, unk8, unkC;
    void FUN_00519860(int, void*);
};
template<class V> class StringMap : public stdext::hash_map<std::wstring, V> {
public:
    typedef std::list<std::pair<const std::wstring, V> > List;
    typedef std::pair<typename List::iterator, bool> Position;
    StringMap(int);
    ~StringMap();
    unsigned char Insert(const std::wstring&, const unsigned&);
    void* insert(int*, void*);
    int pred;
    List nodes;
    BoneBuckets buckets;
    int unk20, unk24;
    std::wstring defaultName;
    V defaultValue;
    __forceinline Position FirstPosition() {
        Position pos;
        if (!nodes.empty()) { pos.first = nodes.begin(); pos.second = true; }
        return pos;
    }
    __forceinline const std::wstring& GetKey(const Position& pos) {
        return pos.second ? pos.first->first : defaultName;
    }
    __forceinline void Next(Position& pos) {
        if (pos.second) {
            ++pos.first;
            if (!(pos.first != nodes.end())) pos.second = false;
        }
    }
    __forceinline void Reset() {
        List* lp = &nodes;
        lp->clear();
        int n = (int)lp->head;
        struct Pair { void* p; int n; } loc;
        loc.p = lp;
        loc.n = n;
        buckets.FUN_00519860(9, &loc);
        unk20 = 1;
        unk24 = 1;
    }
};
namespace FacialAnimation {
class IFacialAnimationBlueprint : public Graphics::IMemoryFootprint {};
class FacialAnimationBlueprint : public IFacialAnimationBlueprint {
public:
    virtual ~FacialAnimationBlueprint();
    virtual void GetMemoryFootprint(int*, int*);
    virtual int GetBoneIndex(void*);
    virtual void vf0C();
    FacialAnimationBlueprint(OC3Ent::Face::FxActor*);
    OC3Ent::Face::FxActor* actor;
    StringMap<int> boneIndices;
};
}


