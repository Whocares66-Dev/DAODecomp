#pragma once
#include <LocString.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
class CCItem;
namespace ECBase {
template<class T> struct ECDynArray {
    void* unk0; T* first; T* last; void* unk1;
    void* operator=(void* other);
    void Clear(bool);
    bool Contains(const T& value) throw();
    static T s_default;
    unsigned int Size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& at(unsigned int n) { if (!(n < Size())) _invalid_parameter_noinfo(); return *(first + n); }
    T& operator[](unsigned int i) { if (i < Size()) return at(i); return s_default; }
};
}
namespace std {
template<class T> struct vector : ECBase::ECDynArray<T> {
    vector() {}
    vector(unsigned int count);
    void push_back(const T& value);
    vector(const vector& other);
    using ECBase::ECDynArray<T>::operator=;
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}
struct KeyHead { int index; int group; KeyHead() { index = 0; group = 0; } };
struct KeyTail { int slot; int set; int field10; int field14; KeyTail() { slot = 0xff; set = -1; field10 = -1; field14 = -1; } };
struct ItemLocationKey { KeyHead head; KeyTail tail; };
#ifndef ITEMMOVE_EXTERNAL_LOCATION_TYPES
#define V(n) virtual void v##n();
#define V10(n) V(n##0) V(n##1) V(n##2) V(n##3) V(n##4) V(n##5) V(n##6) V(n##7) V(n##8) V(n##9)
class CCItem { public: V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7) V10(8) V10(9) V(100) V(101) virtual void ForScript_DestroyObject(int); };
#endif
class ItemLocation;
class ItemMove {
public:
    unsigned char success;
    ItemLocationKey key;
    CCItem* item;
    std::vector<CCItem*> displaced;
    unsigned char itemChanged;
    int count;
    LocString message;
    void* operator=(void* other);
    ItemMove(const ItemMove& other);
    ~ItemMove();
    ItemMove();
    void DestroyDisplacedItems();
    void MoveItemsTo(ItemLocation* holder);
};
#ifndef ITEMMOVE_EXTERNAL_LOCATION_TYPES
class ItemLocation { public: static ItemMove MoveItemFindingPlace(void* item, ItemLocation* dest); };
#endif
