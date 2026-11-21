struct RefObj {
    int pad[3];
    int refs;
    void FUN_009802B0();
};

struct Elem {
    int value;
    RefObj* p;
};

struct ElemArray {
    Elem* data;
    int size;
    void FUN_00934CD0(int n);
    __forceinline Elem* AppendSlot(int count) {
        FUN_00934CD0(count);
        return &data[size - 1];
    }
};

struct GASAsFunctionObject {
    char pad[0x54];
    ElemArray arr;
    Elem* FUN_00935CC0(int value, RefObj** source);
};

// Appends an (int, ref-counted pointer) element to the array at +0x54.
// FUNCTION: 0x00935CC0
Elem* GASAsFunctionObject::FUN_00935CC0(int value, RefObj** source) {
    Elem* e = arr.AppendSlot(arr.size + 1);
    e->value = value;
    RefObj* n = *source;
    n->refs++;
    RefObj* o = e->p;
    if (--o->refs == 0)
        o->FUN_009802B0();
    e->p = n;
    return e;
}
