class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct ItemObject;

struct ItemMethods {
    void* unk0;
    void (__fastcall *Release)(ItemObject*, void*);
};

struct ItemObject {
    int unk0, unk4;
    ItemMethods* unk8;
};

struct Element {
    unsigned unk0;
    ItemObject* unk4;
};

struct ArrayData {
    Element* data;
    unsigned count;
    unsigned capacity;

    void FUN_00933B10(volatile unsigned requested);
    void FUN_00951750(unsigned newSize);
};

__forceinline void Release(ItemObject*& object) {
    if (object) {
        object->unk8->Release(object, 0);
    }
}

__forceinline void ClearCapacity(ArrayData* self, unsigned packed) {
    unsigned flags = packed >> 30;
    if (flags) {
        if ((unsigned char)(flags >> 1) & 1) {
            if ((packed & 0x3fffffff) > 0) return;
        }
        if (flags & 1) return;
    }

    self->capacity = packed & 0xc0000000;
    if (self->data) GMemory::Free(self->data);
    self->data = 0;
}

// Resizes the array, releasing removed references and clearing newly added references.
// FUNCTION: 0x00951750
void ArrayData::FUN_00951750(unsigned newSize) {
    unsigned oldSize = count;
    unsigned firstNew = oldSize;
    count = newSize;
    for (unsigned i = newSize; i < oldSize; ++i) {
        Release(data[i].unk4);
    }

    unsigned packed = capacity;
    unsigned allocated = packed & 0x3fffffff;
    if (!newSize) {
        ClearCapacity(this, packed);
    } else if (count > allocated || count <= (allocated >> 1)) {
        FUN_00933B10((count >> 2) + count);
    }

    for (unsigned i = firstNew; i < newSize; ++i) {
        Element* element = data + i;
        if (element) element->unk4 = 0;
    }
}
