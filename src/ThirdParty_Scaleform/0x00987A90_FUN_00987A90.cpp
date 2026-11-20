struct FUN_00987A90Owner {
    int pad[5];
    int* table;
    int* FUN_00987A90(int* param_1, int param_2, int* param_3);
};

struct ItemAt1C { int pad[7]; int offset; };

extern char DAT_00C3FB73;
int FUN_00986000(int param_1, int param_2, int param_3);

// FUNCTION: 0x00987A90
// Resolves the supplied key in the table and fills the returned table/index pair.
int* FUN_00987A90Owner::FUN_00987A90(int* param_1, int param_2, int* param_3) {
    int* piVar1 = (int*)((char*)this + 0x14);
    int iVar2 = FUN_00986000((int)piVar1, (int)&param_2, (int)&DAT_00C3FB73);
    if (iVar2 != -1) {
        if (param_3 != 0) {
            ItemAt1C* item = ((ItemAt1C**)*(int*)piVar1)[iVar2];
            *param_3 = param_2 - item->offset;
        }
        param_1[0] = (int)piVar1;
        param_1[1] = iVar2;
        return param_1;
    }
    param_1[0] = 0;
    param_1[1] = -1;
    return param_1;
}
