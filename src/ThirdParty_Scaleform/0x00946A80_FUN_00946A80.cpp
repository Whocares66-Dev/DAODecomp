struct Data {
    int pad0[8];
    unsigned char unk20;
};

struct Context {
    Data* unk0;
    int unk4;
    void FUN_009459B0(int* out);
    int FUN_00946A80();
};

__forceinline int ShouldProcessStatus(unsigned char status)
{
    if (status == 1)
        return 0;
    if (status & 0x80)
        return 1;
    return 0;
}

// Processes negative status values and returns the stored result.
// FUNCTION: 0x00946A80
int Context::FUN_00946A80()
{
    int local_14[5];
    while (ShouldProcessStatus(unk0->unk20) != 0)
        FUN_009459B0(local_14);
    return unk4;
}
