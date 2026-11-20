class GArrayDataBase {
public:
    unsigned int** data;
    unsigned int count;
    void Resize(unsigned int newSize);
};

namespace GMemory {
void __stdcall Free(void* ptr);
}

struct GArrayElem {
    unsigned char kind;
    void FUN_00983360();
};

class GArrayOwner {
public:
    char pad0[0x34];
    GArrayDataBase items;   // 0x34
    void FUN_009B6A50();
};

// Removes the first element of the pointer array, freeing it, and shifts the rest down.
// FUNCTION: 0x009B6A50
void GArrayOwner::FUN_009B6A50()
{
    if (items.count != 0) {
        GArrayDataBase* arr = &items;
        GArrayElem* e = (GArrayElem*)*arr->data;
        if (e) {
            if (e->kind >= 5)
                e->FUN_00983360();
            GMemory::Free(e);
        }
        for (unsigned int i = 1; i < items.count; i++)
            arr->data[i - 1] = arr->data[i];
        arr->data[items.count - 1] = 0;
        arr->Resize(items.count - 1);
    }
}
