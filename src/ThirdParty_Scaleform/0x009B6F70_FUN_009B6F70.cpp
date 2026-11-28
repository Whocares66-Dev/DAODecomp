#include "gfx/GMemory.h"
struct Item
{
    int pad[4];
    Item *FUN_00982A50(const void *source);
};
template <class T> struct GArrayDataBase
{
    int *data;
    unsigned size;
    unsigned capacity;
    void Resize(unsigned newSize);
};
struct Owner
{
    char pad0[0x34];
    GArrayDataBase<int> items;
    void FUN_009B6F70(const void *source);
};
// FUNCTION: 0x009B6F70
void Owner::FUN_009B6F70(const void *source)
{
    Item *item = (Item *)GMemory::Alloc(0x10);
    unsigned result;
    if (item)
    {
        result = (unsigned)item->FUN_00982A50(source);
    }
    else
    {
        result = 0;
    }
    GArrayDataBase<int> *array = &items;
    unsigned newSize = array->size + 1;
    array->Resize(newSize);
    array->data[newSize - 1] = result;
}
