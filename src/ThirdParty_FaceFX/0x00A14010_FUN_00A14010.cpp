struct Elem {
    char pad[0x20];
    Elem* FUN_00A13BD0(Elem* other);
};
struct Node {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void Copy(Node* dst);
    char pad4[0xC];
    float unk10;
    float unk14;
    int unk18;
    char pad1C[0x1C];
    Elem* elems;
    int unk3C;
    unsigned count;
    void FUN_00A12D10(void* other);
    int FUN_00A13FA0(void* key);
};

// FUNCTION: 0x00A14010
void Node::Copy(Node* dst) {
    if (dst) {
        dst->FUN_00A12D10(&pad4[0]);
        dst->unk10 = unk10;
        dst->unk14 = unk14;
        dst->unk18 = unk18;
        unsigned n = count;
        for (unsigned i = 0; i < n; i++) {
            Elem* e = &elems[i];
            int idx = dst->FUN_00A13FA0((char*)e + 4);
            if (idx != -1)
                dst->elems[idx].FUN_00A13BD0(e);
        }
    }
}
