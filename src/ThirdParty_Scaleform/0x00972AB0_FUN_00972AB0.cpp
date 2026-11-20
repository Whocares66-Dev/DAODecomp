struct Node { int pad[508]; Node* next; };
struct Buffer { Node* head; int unk4; int unk8; int unkC; };
void __stdcall Free(void* ptr);

// Clears the buffer and frees its linked nodes.
// FUNCTION: 0x00972AB0
void __fastcall FUN_00972AB0(Buffer* self) {
    Node* node = self->head;
    while (node) {
        Node* next = node->next;
        Free(node);
        node = next;
    }
    self->head = 0;
    self->unk4 = 0;
    self->unk8 = 0x7f;
    self->unkC = 0;
}
