#pragma once
#include "Resources.h"
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class A, class B> struct pair {
    __forceinline pair() : first(), second() {}
    A first;
    B second;
};
struct _Iterator_base { const void* _Mycont; };
template<class T> class list {
public:
    struct Node { Node* next; Node* prev; T value; };
    class const_iterator : public _Iterator_base {
    public:
        Node* _Ptr;
        __forceinline const_iterator() : _Ptr(0) {}
        __forceinline const_iterator(Node* node, const list* owner) : _Ptr(node) {
            if (!(owner != 0)) _invalid_parameter_noinfo();
            _Mycont = owner;
        }
        __forceinline const T& operator*() const {
            if (!(_Mycont != 0)) _invalid_parameter_noinfo();
            if (!(_Ptr != ((list*)_Mycont)->head)) _invalid_parameter_noinfo();
            return _Ptr->value;
        }
        __forceinline const_iterator& operator++() {
            if (_Mycont == 0) _invalid_parameter_noinfo();
            if (_Ptr == ((const list*)_Mycont)->head) _invalid_parameter_noinfo();
            _Ptr = _Ptr->next;
            return *this;
        }
        __forceinline const T* operator->() const {
            return &(**this);
        }
        __forceinline bool operator==(const const_iterator& other) const {
            if (!(_Mycont != 0 && _Mycont == other._Mycont)) _invalid_parameter_noinfo();
            return _Ptr == other._Ptr;
        }
        __forceinline bool operator!=(const const_iterator& other) const {
            return !(*this == other);
        }
    };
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
    __forceinline const_iterator const_begin() { return const_iterator(head->next, this); }
    __forceinline const_iterator const_end() { return const_iterator(head, this); }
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
class FxAnimSet;
class FxActor {
public:
    void MountAnimSet(FxAnimSet* set, int flag);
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

struct BoneBuckets {
    int unk0, unk4, unk8, unkC;
    void FUN_00519860(int, void*);
    template<class Position> void _Assign_n(unsigned, const Position&);
};
namespace stdext {
template<class T> class _Hash {
public:
    typedef std::list<T> List;
    typedef typename List::const_iterator iterator;
    int pred;
    List nodes;
    BoneBuckets buckets;
    int unk20, unk24;
    iterator erase(iterator where);
    __forceinline iterator begin() { return nodes.const_begin(); }
    __forceinline iterator end() { return nodes.const_end(); }
    struct _List_position {
        iterator pos;
        __forceinline _List_position(iterator it) : pos(it._Ptr, (const List*)it._Mycont) {}
    };
    __forceinline void clear() {
        nodes.clear();
        buckets._Assign_n<_List_position>(9, end());
        unk20 = 1;
        unk24 = 1;
    }
    __forceinline bool empty() const { return nodes.empty(); }
};
template<class K, class V> class hash_map : public _Hash<std::pair<const K, V> > {
public:
    typedef typename _Hash<std::pair<const K, V> >::iterator iterator;
    void find_pair(void* out, void* key);
    unsigned char insert(void* key, void** value);
    iterator lower_bound(const K& key);
    __forceinline iterator find(const K& key) { return lower_bound(key); }
};
}
template<class V> class StringMap : public stdext::hash_map<std::wstring, V> {
public:
    typedef std::list<std::pair<const std::wstring, V> > List;
    typedef std::pair<typename List::iterator, bool> Position;
    StringMap(int);
    ~StringMap();
    unsigned char Insert(const std::wstring&, const unsigned&);
    void* insert(int*, void*);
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


