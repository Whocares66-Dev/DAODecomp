namespace OC3Ent { namespace Face { void FxFree(void*, unsigned int); } }
void FUN_00A0FDB0(bool);
struct FaceBuffer {
    int* data; int count; int cap;
    __forceinline void Clear() {
        OC3Ent::Face::FxFree(data, count * 4);
        count = 0;
        data = 0;
        cap = 0;
    }
};
__forceinline void Destroy(FaceBuffer* p) { if (p) p->Clear(); }
extern FaceBuffer* DAT_00C4BD64;
// Frees the global FaceBuffer and clears the pointer.
// FUNCTION: 0x00A0FE40
void FUN_00A0FE40() {
    FUN_00A0FDB0(0);
    Destroy(DAT_00C4BD64);
    OC3Ent::Face::FxFree(DAT_00C4BD64, 0x0c);
    DAT_00C4BD64 = 0;
}
