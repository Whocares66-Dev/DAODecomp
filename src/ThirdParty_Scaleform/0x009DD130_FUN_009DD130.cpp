struct Node { int pad[0x13d8 / 4]; Node* next; };
struct Buffer { Node* head; int unk4; int unk8; int unkC; };
void __stdcall Free(void* ptr);

// Frees the linked nodes, then resets the buffer.
// FUNCTION: 0x009DD130
void __fastcall FUN_009DD130(Buffer* self) {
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
