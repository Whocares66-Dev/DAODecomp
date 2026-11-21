typedef void (*Callback)();
void FUN_00437B70(); void FUN_00432060(); void FUN_004320B0(); void FUN_00431FE0(); void FUN_00432020(); void FUN_00437BA0(); void FUN_00432070(); void FUN_00431FF0(); void FUN_00432030();
int FUN_0041E7E0(int,int,int);
void __fastcall FUN_00438090(int*, int, Callback, int);
void __fastcall FUN_004380E0(int*, void*, Callback, int, int, int);
// Dispatches an error to the callback for the operation.
// FUNCTION: 0x00432700
void __fastcall FUN_00432700(int* self, int, int op, int error) {
 if (error == 0xa0 || error == 0xa3) FUN_0041E7E0(0x41434354,0x45525252,error);
 if (op == 2) { int* p = (int*)self[0x70/4]; if (!p) p = self+0x30/4; ((void (__thiscall *)(int*, Callback, int))FUN_00438090)(p,FUN_00437B70,error); return; }
 if (op == 3) { int* p = (int*)self[0x70/4]; if (!p) p = self+0x30/4; ((void (__thiscall *)(int*, Callback, int))FUN_00438090)(p,FUN_00432060,error); return; }
 if (op == 4) { int* p = (int*)self[0x70/4]; if (!p) p = self+0x30/4; ((void (__thiscall *)(int*, Callback, int))FUN_00438090)(p,FUN_004320B0,error); return; }
 if (op == 5) { int* p = (int*)self[0x70/4]; if (!p) p = self+0x30/4; ((void (__thiscall *)(int*, Callback, int))FUN_00438090)(p,FUN_00431FE0,error); return; }
 if (op == 6) { ((void (__thiscall *)(int*, Callback, int, int, int))FUN_004380E0)(self[0x70/4] ? (int*)self[0x70/4] : self+0x30/4,FUN_00432020,error,0,0); return; }
 if (op == 7) { ((void (__thiscall *)(int*, Callback, int, int, int))FUN_004380E0)(self[0x70/4] ? (int*)self[0x70/4] : self+0x30/4,FUN_00437BA0,error,0,0); return; }
 if (op == 8) { int* p = (int*)self[0x70/4]; if (!p) p = self+0x30/4; ((void (__thiscall *)(int*, Callback, int))FUN_00438090)(p,FUN_00432070,error); return; }
 if (op == 9) { int* p = (int*)self[0x70/4]; if (!p) p = self+0x30/4; ((void (__thiscall *)(int*, Callback, int))FUN_00438090)(p,FUN_00431FF0,error); return; }
 if (op == 10) { int* p = (int*)self[0x70/4]; if (!p) p = self+0x30/4; ((void (__thiscall *)(int*, Callback, int))FUN_00438090)(p,FUN_00432030,error); }
}


