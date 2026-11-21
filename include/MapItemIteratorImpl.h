#pragma once
void __cdecl _invalid_parameter_noinfo();
class CCItem;
struct MapItemNode { char pad0[0x10]; int value; };
struct MapItemTreeOwner { char pad0[4]; MapItemNode* head; };
struct MapItemHeader { int* first; };
struct MapItemMap { char pad0[4]; MapItemHeader* head; };
struct KV { int first; int second; };
struct TNode { void* left; void* parent; void* right; KV val; };
struct TTree { int unk0; TNode* head; };
struct Elem;
namespace std {
template<class K, class V> struct map {
    struct _Node { _Node* _Left; };
    struct iterator {
        const map* _Mycont; _Node* _Ptr;
        iterator() : _Mycont(0), _Ptr(0) {}
        iterator(_Node* p, const map* c) : _Mycont(c), _Ptr(p) {}
    };
    int unk0; _Node* _Myhead; unsigned int _Mysize;
    iterator begin() { return iterator(_Myhead->_Left, this); }
    bool empty() const { return _Mysize == 0; }
};
template<class T> struct _Tree { struct const_iterator {
    MapItemTreeOwner* owner; MapItemNode* node; unsigned char valid;
    void _Inc();
}; };
template<class K> struct _Tree_const_iterator { void _Dec(); };
}
struct TreeIter {
    MapItemTreeOwner* owner; MapItemNode* node;
    TreeIter() : owner(0), node(0) {}
    TreeIter& operator=(std::map<unsigned int, CCItem*>::iterator x) { owner = (MapItemTreeOwner*)x._Mycont; node = (MapItemNode*)x._Ptr; return *this; }
    int* Ptr() {
        if (owner == 0) _invalid_parameter_noinfo();
        if (node == owner->head) _invalid_parameter_noinfo();
        return &node->value;
    }
    __forceinline KV* arrow() const {
        if (owner == 0) _invalid_parameter_noinfo();
        if (node == owner->head) _invalid_parameter_noinfo();
        return &((TNode*)node)->val;
    }
};
class ItemIteratorImpl {
public:
    ItemIteratorImpl() {}
    virtual ~ItemIteratorImpl();
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual bool IsValid() = 0;
    virtual int Current() = 0;
    virtual void CurrentId() = 0;
    virtual void* CurrentLocation(void* outRecord) = 0;
};
class MapItemIteratorImpl : public ItemIteratorImpl {
public:
    MapItemIteratorImpl(void* map);
    virtual ~MapItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual bool IsValid();
    virtual int Current();
    virtual void CurrentId();
    int Key();
    std::map<unsigned int, CCItem*>* map;
    TreeIter it;
    union { unsigned char valid; volatile bool validVolatile; };
};

