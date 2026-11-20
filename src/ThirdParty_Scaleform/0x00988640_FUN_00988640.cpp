struct Ref;
struct RefOps { void (__thiscall *AddRef)(Ref*); void (__fastcall *Release)(Ref*, int); };
struct Ref { int unk0; int unk4; RefOps* unk8; };
struct Entry { int unk0; int unk4; Ref* unk8; };
struct Array {
    Entry* unk0; unsigned unk4;
    void FUN_00986B80(unsigned);
    void FUN_00988640(const Array&);
};
// Copies the array entries and updates their reference counts.
// FUNCTION: 0x00988640
void Array::FUN_00988640(const Array& other) {
    FUN_00986B80(other.unk4);
    for (unsigned i = 0; i < unk4; ++i) {
        Entry* src = &other.unk0[i];
        Entry* dst = &unk0[i];
        dst->unk0 = src->unk0;
        dst->unk4 = src->unk4;
        Ref* incoming = src->unk8;
        if (incoming) incoming->unk8->AddRef(incoming);
        Ref* outgoing = dst->unk8;
        if (outgoing) outgoing->unk8->Release(outgoing, 0);
        dst->unk8 = src->unk8;
    }
}

