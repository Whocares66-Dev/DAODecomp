struct FUN_00945FA0_Param1 {
    int pad0[2];
    unsigned count;
    int pad0c[2];
    unsigned* data;
};
struct FUN_009D42A0_This {
    void FUN_009D42A0(const float* a, const float* b);
};
// FUNCTION: 0x00945FA0
void FUN_00945FA0(FUN_00945FA0_Param1* param1, FUN_009D42A0_This* param2)
{
    unsigned i = 0;
    if (param1->count > 0) {
        do {
            float* p = (float*)param1->data[i >> 8] + (i & 0xff) * 2;
            param2->FUN_009D42A0(p, p + 1);
            ++i;
        } while (i < param1->count);
    }
}

