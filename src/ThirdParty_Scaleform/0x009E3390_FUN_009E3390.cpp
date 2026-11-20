struct GFxVertexInterface_XY16iCF32
{
    int pad0[2];
    int unk8;
};

// FUNCTION: 0x009E3390
void __stdcall FUN_009E3390(GFxVertexInterface_XY16iCF32* param_1, int param_2)
{
    param_1->unk8 = param_2;
}
