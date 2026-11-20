struct Node {
    Node* list;
    Node* next;
    int* owner;
    int a;
    int b;
    int c;
    int d;
    int e;
};

struct List {
    int unk0;
    Node* tail;
    Node* FUN_0041B3A0();
    // Links a new tracking node for an allocation into the list.
    void FUN_0041B400(int* p, int off, int size, int d, int c, int e);
};

// FUNCTION: 0x0041B400
void List::FUN_0041B400(int* p, int off, int size, int d, int c, int e)
{
    if (p) {
        if (size == 0) {
            *p = 0;
            return;
        }
        p[1] = 0xcccccccc;
        *(int*)((char*)p + off + 8) = 0xcccccccc;
        Node* n = FUN_0041B3A0();
        n->c = c;
        n->a = off;
        n->b = size;
        n->next = 0;
        n->owner = p;
        n->d = d;
        n->e = e;
        *p = (int)n;
        n->next = tail;
        n->list = (Node*)this;
        *(Node**)tail = n;
        tail = n;
    }
}
