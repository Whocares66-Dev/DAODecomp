struct ValueAt4 {
    int pad;
    float value;
};

// Compares the float at offset 4 in two values.
// FUNCTION: 0x009E37D0
int FUN_009E37D0(const ValueAt4* a, const ValueAt4* b)
{
    if (a->value < b->value) {
        return 1;
    }
    return 0;
}
