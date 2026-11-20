typedef struct {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    int unk4;
    void* unk8;
} Node;
typedef struct {
    int pad0[4];
    Node* unk10;
    void FUN_0041F620();
} Context;
// Calls slot 2 on every node in the linked list at offset 0x10.
// FUNCTION: 0x0041F620
void Context::FUN_0041F620() {
    for (Node* p = unk10; p; p = static_cast<Node*>(p->unk8))
        p->slot2();
}
