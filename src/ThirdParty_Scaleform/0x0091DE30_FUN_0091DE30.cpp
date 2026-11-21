class Waiter { public: void FUN_00918AE0(int arg); };
struct Data { char pad0[0x14]; int unk14; int unk18; char pad1c[0x14]; int unk30; };
class FUN_00913F80_Class { public: bool FUN_00913F80(int, int, int, int, int); };
class FUN_0091DE30_Class {
public:
    char pad0[0x18]; Data* unk18;
    char pad1c[0x0c]; Waiter* unk28;
    char pad2c[4]; FUN_00913F80_Class unk30;
    char pad31[0x243]; int unk274;
    bool FUN_0091DE30(int arg);
};
// Calls the embedded operation and notifies the waiter when it succeeds.
// FUNCTION: 0x0091DE30
bool FUN_0091DE30_Class::FUN_0091DE30(int arg) {
    Data* p = unk18;
    int z = p->unk18; int y = p->unk30; int x = p->unk14;
    if (!unk30.FUN_00913F80(arg, x, y, z, 1)) return false;
    unk28->FUN_00918AE0((int)&unk274);
    return true;
}
