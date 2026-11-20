struct LinkHolder {
    int pad0[0xb14 / 4];
    int* unkB14;
    void FUN_0094D510(int* link);
};

// Appends the supplied link to the chain at +0xb14.
// FUNCTION: 0x0094D510
void LinkHolder::FUN_0094D510(int* link) {
    int* node = unkB14;
    if (node == 0) {
        unkB14 = link;
        return;
    }
    while (*node != 0)
        node = (int*)*node;
    *node = (int)link;
}
