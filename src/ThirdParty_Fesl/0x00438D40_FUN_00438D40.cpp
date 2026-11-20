struct Node { Node* next; int unk4; int unk8; };
struct Container { int unk0; Node* head; int* Get(int index); };
// Returns the indexed list element payload, or null when out of range.
// FUNCTION: 0x00438D40
int* Container::Get(int index)
{
    int n = index;
    if (n < 0) return 0;
    Node* p = head;
    Node* end = reinterpret_cast<Node*>(reinterpret_cast<char*>(this) + 4);
    unsigned count = 0;
    if (p != end) {
        do { p = p->next; ++count; } while (p != end);
        if ((unsigned)n < count) {
            p = end->next;
            if (n <= 0) return &p->unk8;
            int i = n;
            do { --i; p = p->next; } while (i != 0);
            return &p->unk8;
        }
    }
    return 0;
}
