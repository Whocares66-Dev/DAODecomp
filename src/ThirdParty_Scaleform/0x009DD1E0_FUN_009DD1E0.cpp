struct Node { int pad[1143]; Node* next; };
struct Buffer { Node* head; int unk4; int unk8; int unkC; };
namespace GMemory { void __stdcall Free(void* ptr); }

// Clears the buffer and frees its linked nodes.
// FUNCTION: 0x009DD1E0
void __fastcall FUN_009DD1E0(Buffer* self) {
    Node* node = self->head;
    while (node) {
        Node* next = node->next;
        GMemory::Free(node);
        node = next;
    }
    self->head = 0;
    self->unk4 = 0;
    self->unk8 = 0x7f;
    self->unkC = 0;
}
