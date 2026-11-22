#include "ItemIteratorHandle.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void ReserveIfAboveSize(unsigned int n);
};
}

class ItemLocationIterator : public ItemIterator {
public:
    virtual void Next();
    virtual void unk08();
    virtual bool IsValid();
    virtual void* Current();
};

static __forceinline bool IsValid(const ItemIteratorHandle& it)
{
    return it.handle && static_cast<ItemLocationIterator*>(it.handle)->IsValid();
}

static __forceinline void* Current(const ItemIteratorHandle& it)
{
    return it.handle ? static_cast<ItemLocationIterator*>(it.handle)->Current() : 0;
}

static __forceinline void Next(const ItemIteratorHandle& it)
{
    if (it.handle) static_cast<ItemLocationIterator*>(it.handle)->Next();
}

class ItemLocation : public ItemContainer {
public:
    int GetItemCount();
    void AppendItemsTo(void* outVector);
};

// FUNCTION: 0x00761870
void ItemLocation::AppendItemsTo(void* outVector)
{
    unsigned int n = GetItemCount();
    ECBase::ECDynArray<void*>* out = (ECBase::ECDynArray<void*>*)outVector;
    out->ReserveIfAboveSize(n);
    {
        ItemIteratorHandle it(this);
        while (IsValid(it)) {
            if (Current(it)) {
                void* item = Current(it);
                ((std::vector<void*>*)out)->push_back(item);
            }
            Next(it);
        }
    }
}
