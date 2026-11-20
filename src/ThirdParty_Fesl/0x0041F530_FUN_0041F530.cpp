#include <string.h>
struct Node {
    virtual ~Node();
    virtual void v1();
    virtual void v2();
    virtual const char* Name();
    Node* next;
    Node* prev;
};
struct List {
    int unk0, unk4, unk8;
    Node* first;
    Node* last;
    void FUN_0041F530(Node* node);
};
// Adds a node unless another node has the same name.
// FUNCTION: 0x0041F530
void List::FUN_0041F530(Node* node) {
    if (!first) { last = node; first = node; return; }
    Node* p = first;
    do {
        if (strcmp(p->Name(), node->Name()) == 0) { delete node; return; }
        p = p->next;
    } while (p);
    last->next = node;
    node->prev = last;
    last = node;
}



