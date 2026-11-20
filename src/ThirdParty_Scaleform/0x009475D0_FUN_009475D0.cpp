struct ScaleformObject;

struct ScaleformObject {
    int unk0;
    int unk4;
    int pad[6];
    unsigned char state;
    char pad21[0xB];
    int unk2C;
    int unk30;
    char pad34[0x20];
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    __declspec(noalias) ScaleformObject* FUN_00946A50(ScaleformObject* object);
    void FUN_00944C90();
    void FUN_009475D0();
};

// Walks the object's children, accumulating offsets according to the state.
// FUNCTION: 0x009475D0
void ScaleformObject::FUN_009475D0() {
    struct Iter {
        ScaleformObject* node;
        int idx;
        __forceinline bool IsEnd() const { unsigned char s = node->state; return s == 1 || !(s & 0x80); }
    } it;
    ((ScaleformObject*)&it)->FUN_00946A50(this);


    while (!it.IsEnd()) {
        switch (state) { case 0x84: {
            unk2C += unk64;
            unk30 += unk68;
        break; } case 0x85: {
            unk2C += unk5C + unk54;
            unk30 += unk60 + unk58;
            ++it.idx;
            FUN_00944C90();
            continue;
        }
        }
        it.idx++;
        FUN_00944C90();
    }
}





