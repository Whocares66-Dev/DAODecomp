namespace GMemory { void __stdcall Free(void* ptr); }

struct Node;
struct NodeVt {
    void (__fastcall *f0)(Node* n);
    void (__fastcall *f1)(Node* n, int a);
};
struct Node {
    int unk0;
    int unk4;
    NodeVt* vt;
};
struct RefBlock {
    int refCount;
    char flag;
};

struct Holder {
    char pad[0xac4];
    RefBlock* block;
    Node* node;
    bool Check(Node* other);
};

// Drops an unflagged ref block, then finalises the node and compares it to other.
// FUNCTION: 0x0092B830
bool Holder::Check(Node* other)
{
    if (node != 0 && block->flag == 0) {
        RefBlock* b = block;
        if (b != 0) {
            if (--b->refCount == 0)
                GMemory::Free(b);
        }
        block = 0;
        node = 0;
    }
    Node* n = node;
    if (n != 0) {
        n->vt->f0(n);
        n->vt->f0(n);
        n->vt->f1(n, 0);
    }
    bool r = (n == other);
    if (n != 0)
        n->vt->f1(n, 0);
    return r;
}
