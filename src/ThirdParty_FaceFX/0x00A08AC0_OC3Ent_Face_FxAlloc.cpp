namespace OC3Ent { namespace Face {
class FxStorage {
public:
    unsigned char* unk0;
    int unk4;
    unsigned char unk8, unk9;
    char padA[2];
    FxStorage* unkC;
    void FUN_00A08540(int, unsigned char);
    __forceinline void* Alloc(unsigned int stride) {
        if (!unk9) return 0;
        unsigned char* result = unk0 + unk8 * stride;
        unk8 = *result;
        --unk9;
        return result;
    }
};
extern unsigned char DAT_00C3FC54;
extern void* (__cdecl *DAT_00C3FC58)(unsigned int);
struct FxMemoryPool { unsigned int unk0; unsigned char unk4; char pad5[3]; FxStorage* unk8;
__forceinline void* Alloc() {
                FxStorage* p = unk8;
                FxStorage* last = 0;
                while (p) {
                    if (p->unk9) {
                        return p->Alloc(unk0);
                    }
                    last = p;
                    p = p->unkC;
                }
                p = (FxStorage*)DAT_00C3FC58(16);
                p->unkC = 0;
                last->unkC = p;
                p->FUN_00A08540(unk0, unk4);
                return p->Alloc(unk0);
}
};
extern FxMemoryPool DAT_00C3FC68[16];
// FUNCTION: 0x00A08AC0
void* __cdecl FxAlloc(unsigned int size) {
    if (DAT_00C3FC54) {
        for (unsigned int i = 0; i < 16; ++i) {
            if (DAT_00C3FC68[i].unk0 >= size) {
                return DAT_00C3FC68[i].Alloc();
            }
        }
    }
    return DAT_00C3FC58(size);
}
} }

