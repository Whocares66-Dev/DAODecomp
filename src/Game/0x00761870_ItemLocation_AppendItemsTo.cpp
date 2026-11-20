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

class ItemIterator {
public:
    virtual void unk00();
    virtual void Next();
    virtual void unk08();
    virtual bool IsValid();
    virtual void* Current();
};

class ItemContainer {};

class ItemIteratorHandle {
public:
    ItemIteratorHandle(ItemContainer* container);
    ~ItemIteratorHandle();
    ItemIterator* handle;
    __forceinline bool IsValid() { return handle && handle->IsValid(); }
    __forceinline void* Current() { return handle ? handle->Current() : 0; }
    __forceinline void Next() { if (handle) handle->Next(); }
};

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
        while (it.IsValid()) {
            if (it.Current()) {
                void* item = it.Current();
                ((std::vector<void*>*)out)->push_back(item);
            }
            it.Next();
        }
    }
}
