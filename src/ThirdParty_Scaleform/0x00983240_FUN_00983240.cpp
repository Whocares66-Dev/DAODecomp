struct RefThingCtor {
    unsigned char tag;
    unsigned char pad1, pad2, pad3;
    int unk4;
    int FUN_00982CA0(int param);
    int FUN_00983120(int param);
    int FUN_00983240(int param);
};
// Forwards to the appropriate value helper based on the tag and adjusts its result.
// FUNCTION: 0x00983240
int RefThingCtor::FUN_00983240(int param)
{
    if (tag == 7) {
        int result = FUN_00982CA0(param);
        if (result != 0)
            return result + 0x6c;
    } else {
        int result = FUN_00983120(param);
        if (result != 0)
            return result + 0x10;
    }
    return 0;
}
