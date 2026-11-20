extern const char DAT_00AE39A0[];
extern const char DAT_00AE4044[];
extern const char DAT_00AE4048[];
struct FeslTypeObject {
    char pad0[0x18]; int unk18; char pad1[0x0c]; int unk28;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};
// FUNCTION: 0x0042DF00
void __stdcall FUN_0042DF00(FeslTypeObject* object, int type)
{
    object->FUN_0041FE20();
    object->unk18 = 0x5247414d;
    object->unk28 = 3;
    switch (type) {
    case 0: object->FUN_00424690(DAT_00AE39A0, DAT_00AE4044); break;
    case 1: object->FUN_00424690(DAT_00AE39A0, DAT_00AE4048); break;
    }
}
