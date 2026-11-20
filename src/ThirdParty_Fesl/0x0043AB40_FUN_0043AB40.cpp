struct Node;
struct FeslAllocator { void* FUN_0041CE80(unsigned, int); };
namespace Fesl { class FeslDateTime { public: FeslDateTime(const FeslDateTime& other); void FUN_00438560(Node*, Node*, Node*, int); }; }
struct Node { Node* next; Node* prev; Fesl::FeslDateTime value; };
// Copies a range of linked records before the given position.
// FUNCTION: 0x0043AB40
void Fesl::FeslDateTime::FUN_00438560(Node* pos, Node* first, Node* last, int unused) {
for (; first != last; first = first->next) {
        Node* node = (Node*)((FeslAllocator*)((char*)this + 8))->FUN_0041CE80(0x80, 0);
        if (&node->value) node->value.Fesl::FeslDateTime::FeslDateTime(first->value);
        node->next = pos;
        node->prev = pos->prev;
        pos->prev->next = node;
        pos->prev = node;
    }
}
