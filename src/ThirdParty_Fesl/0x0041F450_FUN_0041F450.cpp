struct FeslNode {
    virtual ~FeslNode();
    FeslNode* next;
};
struct FeslList {
    int unk0;
    FeslNode* unk4;
    FeslNode* unk8;
    FeslNode* unkC;
    FeslNode* unk10;
};
// Deletes both linked lists and clears their head and tail pointers.
// FUNCTION: 0x0041F450
void __fastcall FUN_0041F450(FeslList* list) {
    FeslNode* p = list->unk4;
    while (p) {
        FeslNode* next = p->next;
        delete p;
        p = next;
    }
    p = list->unkC;
    while (p) {
        FeslNode* next = p->next;
        delete p;
        p = next;
    }
    list->unk4 = 0;
    list->unk8 = 0;
    list->unkC = 0;
    list->unk10 = 0;
}
