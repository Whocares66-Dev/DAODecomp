// Unlinks a node from the owner's doubly linked list (head at +0x18, tail at +0x1c), searching from the head.
struct GListNode {
    int unk0;
    GListNode* next;   // +4
    GListNode* prev;   // +8
};

struct GListOwner {
    char pad0[0x18];
    GListNode* head;   // +0x18
    GListNode* tail;   // +0x1c
    void Remove(GListNode* node);
};

// FUNCTION: 0x00418400
void GListOwner::Remove(GListNode* node)
{
    GListNode* cur = head;
    if (cur != 0) {
        do {
            if (cur == node) {
                goto unlink;
            }
            cur = cur->next;
        } while (cur != 0);
        return;
    unlink:
        if (node->prev != 0) {
            node->prev->next = node->next;
        } else {
            head = node->next;
        }
        if (node->next != 0) {
            node->next->prev = node->prev;
            return;
        }
        tail = node->prev;
    }
}
