struct Payload {
    void FUN_00438FB0();
    void FUN_0041CEC0(void* p, int unused);
};
struct Node { Node* next; int unk4; Payload payload; int pad[29]; };
struct List : Node { void FUN_0043A8C0(); };

// Walks the linked list, cleans up each payload, and frees each node.
// FUNCTION: 0x0043A8C0
void List::FUN_0043A8C0() {
    Node* node = next;
    Node* current;
    while (node != this) {
        current = node;
        node = current->next;
        current->payload.FUN_00438FB0();
        payload.FUN_0041CEC0(current, 0x80);
    }
}
