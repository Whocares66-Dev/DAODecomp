struct ScaleformUnknown {
    int vptr;
    unsigned unk04;
    int FUN_00985120();
};

struct ScaleformWrapper {
    int pad00[7];
    ScaleformUnknown* unk1C;
    int FUN_00990D40();
};

// FUNCTION: 0x00990D40
int ScaleformWrapper::FUN_00990D40() {
    if (unk1C != 0 && (unsigned)((ScaleformUnknown*)((char*)unk1C + 0x1c))->FUN_00985120() > 0)
        return 1;
    return 0;
}