namespace OC3Ent { namespace Face {
    struct FxName { ~FxName(); };
    void FxFree(void* ptr, unsigned size);
} }

struct FxNameElement {
    int unk0;
    OC3Ent::Face::FxName name;
    int unk8;
};

// Frees an array of 12-byte FxName records.
// FUNCTION: 0x00A17350
void __fastcall FUN_00A17350(int* self) {
    FxNameElement* first = (FxNameElement*)self[0];
    FxNameElement* last = first + self[2];
    for (; first != last; ++first) {
        if (first != 0)
            first->name.~FxName();
    }
    OC3Ent::Face::FxFree((void*)self[0], self[1] * 12);
    self[0] = 0;
    self[2] = 0;
    self[1] = 0;
}
