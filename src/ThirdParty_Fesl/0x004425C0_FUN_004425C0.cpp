#include <string.h>
struct Node {
    virtual void vf0();
    virtual void* key();
    virtual void vf8();
    virtual void release();
    Node* next;
};
struct FeslList {
    char pad0[5];
    bool compare;
    char pad6[2];
    int count;
    int freeCount;
    char pad10[4];
    Node* head;
    Node* tail;
    Node* freeHead;
    void FUN_004425C0(void* key, bool release);
};
// Removes a matching node from the active list and moves it to the free list.
// FUNCTION: 0x004425C0
void FeslList::FUN_004425C0(void* key, bool release) {
    Node* previous = 0;
    Node* node = head;
    while (node) {
        if (!compare && node->key() != key) {
        } else if (!compare || memcmp(node->key(), key, 4) == 0) break;
        previous = node;
        node = node->next;
    }
    if (node) {
        if (release) node->release();
        if (previous) previous->next = node->next;
        else head = node->next;
        if (tail == node) tail = previous;
        node->next = freeHead;
        --count;
        ++freeCount;
        freeHead = node;
    }
}
