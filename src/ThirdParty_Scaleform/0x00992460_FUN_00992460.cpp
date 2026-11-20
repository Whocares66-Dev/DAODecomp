#include <string.h>
struct Ptr;
struct Ref { void (__thiscall *AddRef)(Ptr*); };
struct Ptr { int pad[2]; Ref* ref; };
struct Item { int data[10]; Ptr* ptr; char flag; };
class Array {
public:
 Item* data; unsigned size;
 void FUN_009244B0(unsigned);
 void FUN_00992460(unsigned, const Item&);
};
// Inserts an item into the array, retaining its referenced object.
// FUNCTION: 0x00992460
void Array::FUN_00992460(unsigned index, const Item& item) {
 FUN_009244B0(size + 1);
 if (index < size - 1) memmove(data + index + 1, data + index, (size - index - 1) * sizeof(Item));
 Item* dst = data + index;
 if (dst) { memcpy(dst->data, item.data, sizeof(item.data)); Ptr* p = item.ptr; if (p) p->ref->AddRef(p); dst->ptr = item.ptr; dst->flag = item.flag; }
}


