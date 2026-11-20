struct FUN_00420B00_Arg {
    int pad[7];
    unsigned flags;
};

// FUNCTION: 0x00420B00
unsigned __stdcall FUN_00420B00(FUN_00420B00_Arg* param_1)
{
    return param_1->flags >> 30 & 1;
}
