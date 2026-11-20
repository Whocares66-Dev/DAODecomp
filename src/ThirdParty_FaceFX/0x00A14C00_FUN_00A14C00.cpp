namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
struct Element {
    virtual void f0();
    virtual void f1();
    virtual void f2(int);
    int pad[11];
};
struct Array {
    Element* data;
    unsigned capacity;
    unsigned count;
    void FUN_00A14C00();
};
// Destroys the elements and frees the backing array.
// FUNCTION: 0x00A14C00
void Array::FUN_00A14C00() {
    Element* end = data + count;
    for (Element* p = data; p != end; ++p) {
        if (p) p->f2(0);
    }
    OC3Ent::Face::FxFree(data, capacity * sizeof(Element));
    data = 0;
    count = 0;
    capacity = 0;
}
