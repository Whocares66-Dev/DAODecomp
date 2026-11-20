struct Node {
    int unk0;
    void* unk4;
    bool unk8;
    void FUN_00408FE0();
};
// Compares whether exactly one of two lazily initialized pointers is null.
// FUNCTION: 0x004090A0
bool __cdecl FUN_004090A0(Node* a, Node* b) {
    if (!a->unk8) a->FUN_00408FE0();
    if (!b->unk8) b->FUN_00408FE0();
    int same = (!a->unk4 && !b->unk4) || (a->unk4 && b->unk4);
    return !(unsigned char)same;
}
