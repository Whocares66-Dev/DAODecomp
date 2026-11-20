namespace OC3Ent { namespace Face { void FxFree(void*, unsigned int); } }
typedef struct {
    virtual void f0();
    virtual void f1();
    virtual void f2(int);
    char pad[0x50];
} Element;
typedef struct { Element* data; unsigned int capacity; unsigned int size; } Array;
// Destroys each element and frees the backing allocation.
// FUNCTION: 0x00A0C980
void __fastcall FUN_00A0C980(Array* a) {
    Element* end = a->data + a->size;
    for (Element* p = a->data; p != end; ++p) {
        if (p) p->f2(0);
    }
    OC3Ent::Face::FxFree(a->data, a->capacity * sizeof(Element));
    a->data = 0;
    a->size = 0;
    a->capacity = 0;
}

