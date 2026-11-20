// Candidate for 0x00A1DF70 FUN_00A1DF70. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct DirtySDKObject {
    char pad0[0x62ee0];
    int unk62ee0;
};

// FUNCTION: 0x00A1DF70
int FUN_00A1DF70(DirtySDKObject* param_1)
{
    if (param_1->unk62ee0 != 0)
        return 0;
    return -1;
}
