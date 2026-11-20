struct Node {
    Node* unk0; Node* unk4; struct Info* unk8; Node* unkC; Node* unk10; Node* unk14; Node* unk18; void* unk1C; unsigned short unk20, unk22, unk24;
};
__forceinline void link(Node* node, Node* head, Node* tail) { *(Node* volatile*)&node->unk0 = head; *(Node* volatile*)&node->unk4 = tail; head->unk4->unk0 = node; head->unk4 = node; }
struct Info { char pad0[0x18]; unsigned short unk18; char pad1A[2]; unsigned short unk1C; };
struct FUN_009DD7E0_Class {
    char pad0[0x2c]; Node* unk2C; Node* unk30; int unk34; char pad38[0x18]; Node* unk50;
    Node* FUN_009DD2C0(void*, int, int);
    void FUN_009DD7E0(Node*, bool, unsigned int);
};
// Splits a node and links the new node into two lists.
// FUNCTION: 0x009DD7E0
void FUN_009DD7E0_Class::FUN_009DD7E0(Node* n, bool before, unsigned int count) {
    Info* info = n->unk8;
    int remaining = info->unk1C - count;
    Node* added;
    if (before) {
        added = FUN_009DD2C0(n->unk1C, info->unk18, remaining);
        Node* prev = n->unkC;
        added->unk10 = n;
        added->unkC = prev;
        prev->unk10 = added;
        n->unk22 += remaining;
        n->unkC = added;
        info->unk18 = n->unk22;
    } else {
        added = FUN_009DD2C0(n->unk1C, info->unk18 + count, remaining);
        Node* next = n->unk10;
        added->unkC = n;
        added->unk10 = next;
        next->unkC = added;
        n->unk10 = added;
    }
    info->unk1C = count;
    n->unk24 -= remaining;
    link(added, (Node*)&unk2C, unk30);
    ++unk34;
    Node* head2 = (Node*)&pad38;
    added->unk18 = head2->unk18;
    added->unk14 = head2;
    head2->unk18->unk14 = added;
    head2->unk18 = added;
}






