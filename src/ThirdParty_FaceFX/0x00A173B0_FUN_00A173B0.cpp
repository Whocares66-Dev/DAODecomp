namespace OC3Ent { namespace Face {
struct FxName { int value; ~FxName(); };
void FxFree(void*, int);
struct FxNameArray {
    FxName* data;
    int size;
    int capacity;
    ~FxNameArray();
};
} }

// Releases each FxName and then frees the backing allocation.
// FUNCTION: 0x00A173B0
OC3Ent::Face::FxNameArray::~FxNameArray() {
    FxName* end = data + capacity;
    for (FxName* p = data; p != end; ++p) {
        if (p != 0)
            p->~FxName();
    }
    OC3Ent::Face::FxFree(data, size * 4);
    data = 0;
    capacity = 0;
    size = 0;
}
