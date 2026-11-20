#include <string.h>
typedef struct {
    virtual void Destroy(int);
    virtual void vf04();
    virtual void vf08();
    virtual const char* Name();
    void* unk04;
    void* unk08;
} Node;
typedef struct { void* unk00; Node* unk04; Node* unk08; void FUN_0041F4A0(Node*); } FeslList;
// Adds a node unless a node with the same name is already present.
// FUNCTION: 0x0041F4A0
void FeslList::FUN_0041F4A0(Node* node) {
    if (!unk04) { unk08 = node; unk04 = node; return; }
    Node* current = unk04;
    do {
        if (strcmp(current->Name(), node->Name()) == 0) { node->Destroy(1); return; }
        current = (Node*)current->unk04;
    } while (current);
    unk08->unk04 = node;
    node->unk08 = unk08;
    unk08 = node;
}
