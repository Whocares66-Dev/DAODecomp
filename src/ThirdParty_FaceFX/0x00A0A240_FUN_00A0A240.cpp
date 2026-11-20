namespace OC3Ent { namespace Face {
void FxFree(void* p, unsigned int size);
} }

struct FxElem {
    virtual void v0();
    virtual void v1();
    virtual ~FxElem();
    int a, b, c, d;
};

struct FxElemArray {
    FxElem* data;
    unsigned int capacity;
    unsigned int count;
};

// Destroys every 20-byte element of the array, frees the storage and resets it.
// FUNCTION: 0x00A0A240
void __fastcall FUN_00A0A240(FxElemArray* arr)
{
    FxElem* it = arr->data;
    FxElem* end = it + arr->count;
    for (; it != end; ++it) {
        if (it) it->~FxElem();
    }
    OC3Ent::Face::FxFree(arr->data, arr->capacity * sizeof(FxElem));
    arr->data = 0;
    arr->count = 0;
    arr->capacity = 0;
}
