struct FeslGlobal { int pad0[0x70/4]; int unk70; int pad74[(0xb8-0x74)/4]; int unkB8; };
extern FeslGlobal* DAT_00C1D9E4;
int FUN_00426140(FeslGlobal*);
int FUN_004405D0(FeslGlobal*);
// Initializes two fields of the shared Fesl object.
// FUNCTION: 0x00429B60
void FUN_00429B60() { FeslGlobal* p = DAT_00C1D9E4; int a = FUN_00426140(DAT_00C1D9E4); p->unk70 = a; p = DAT_00C1D9E4; int b = FUN_004405D0(DAT_00C1D9E4); p->unkB8 = b; }
