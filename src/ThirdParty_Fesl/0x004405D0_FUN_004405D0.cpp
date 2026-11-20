struct FeslGlobal {
    int pad[0x110 / 4];
    int FUN_00440070(int);
};
void* FUN_0041E210(unsigned);
// FUNCTION: 0x004405D0
int FUN_004405D0(int param) {
    FeslGlobal* p = (FeslGlobal*)FUN_0041E210(0x110);
    if (p != 0) return p->FUN_00440070(param);
    return 0;
}
