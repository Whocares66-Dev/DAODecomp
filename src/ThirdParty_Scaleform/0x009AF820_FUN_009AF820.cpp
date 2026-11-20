struct UnknownAt0 { int unk0; int unk4; };
int FUN_009AF3F0(UnknownAt0*, int, int);
// FUNCTION: 0x009AF820
int FUN_009AF820(UnknownAt0* param1, int param2, int param3)
{
    int result = FUN_009AF3F0(param1, param2, param3);
    if (result == param1->unk4)
        return result + -1;
    return result;
}
