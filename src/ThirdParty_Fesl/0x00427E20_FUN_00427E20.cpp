void FUN_00434FD0();
extern struct { void (__thiscall **unk0)(void*, int); } *DAT_00C1D9E4;
extern struct { void (__thiscall **unk0)(void*, int); } *DAT_00C1DA08;
extern struct { void (__thiscall **unk0)(void*, int); } *DAT_00C1D9E8;
extern struct { int unk0, unk4; void (__cdecl *unk8)(void*, int); } *DAT_00C1D9E0;
extern bool DAT_00C1D9FC, DAT_00C1D9FD;
// Releases Fesl globals and their allocator when owned.
// FUNCTION: 0x00427E20
void FUN_00427E20() {
    FUN_00434FD0();
    if (DAT_00C1D9E4) { DAT_00C1D9E4->unk0[0](DAT_00C1D9E4, 1); DAT_00C1D9E4 = 0; }
    if (DAT_00C1DA08) { DAT_00C1DA08->unk0[15](DAT_00C1DA08, 1); DAT_00C1DA08 = 0; }
    if (DAT_00C1D9FD) { if (DAT_00C1D9E8) DAT_00C1D9E8->unk0[11](DAT_00C1D9E8, 1); DAT_00C1D9E8 = 0; }
    if (DAT_00C1D9FC && DAT_00C1D9E0) {
        if (DAT_00C1DA08) { DAT_00C1DA08->unk0[15](DAT_00C1DA08, 1); DAT_00C1DA08 = 0; }
        DAT_00C1D9E0->unk8(DAT_00C1D9E0, 0); DAT_00C1D9E0 = 0;
    }
}
