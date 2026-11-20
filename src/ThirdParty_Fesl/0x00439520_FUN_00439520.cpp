struct Pair { unsigned a, b; };
struct Node { Node* next; int pad[3]; unsigned key; unsigned value; };
struct Tree { int pad0; int head[4]; int count; Node* freeNodes; struct { void* FUN_0041CE80(unsigned, int); int unk0[3]; } allocator; unsigned size; };
void* __stdcall FUN_0041CE80(unsigned, int);
void __cdecl FUN_00421200(Node*, Node*, void*, int);
// Inserts a node into the tree, taking storage from its free list when available.
// FUNCTION: 0x00439520
void __fastcall FUN_00439520(Tree* self, void*, Node** out, Node* parent, unsigned* value, char flag) {
    int side = !flag && parent != (Node*)&self->head && value[0] >= parent->key;
    Node* node = self->freeNodes;
    if (node) self->freeNodes = node->next;
    else node = (Node*)self->allocator.FUN_0041CE80(self->size, 0);
    if (&node->key) *(struct Pair*)&node->key = *(struct Pair*)value;
    FUN_00421200(node, parent, &self->head, side);
    Node** dest = (Node** volatile&)out;
    ++self->count;
    *dest = node;
}







