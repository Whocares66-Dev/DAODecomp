typedef struct {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    int unk04;
    void* unk08;
} Node;
typedef struct {
    int unk00, unk04;
    void* unk08;
} ListData;
// Calls the third virtual method on each node in the linked list.
// FUNCTION: 0x0041F5E0
void __fastcall FUN_0041F5E0(ListData* list) {
    for (Node* node = (Node*)list->unk08; node; node = (Node*)node->unk08)
        node->vf08();
}

