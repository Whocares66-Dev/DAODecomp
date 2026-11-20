struct FeslElement {
    void* unk0;
    void* unk4;
    int unk8, unkC;
    void FUN_0042A250(void*, void*);
};
// Copies a range of 16-byte elements backward, skipping self-assignment.
// FUNCTION: 0x00438B20
FeslElement* FUN_00438B20(FeslElement* first, FeslElement* last, FeslElement* dest)
{
    while (last != first) {
        --last;
        --dest;
        if (last != dest)
            dest->FUN_0042A250(last->unk0, last->unk4);
    }
    return dest;
}
