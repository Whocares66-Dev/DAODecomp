struct GLock { void Lock(); void Unlock(); };
struct ListNode { ListNode* next; ListNode* prev; int key; };
struct Container { int pad[10]; ListNode* head; GLock lock; void FUN_00913590(int key); };
class GMemory { public: static void __stdcall Free(void* ptr); };
// Removes the matching list node while holding the lock.
// FUNCTION: 0x00913590
void Container::FUN_00913590(int key) {
    lock.Lock();
    ListNode* p = head;
    ListNode* sentinel = (ListNode*)((char*)this + 0x24);
    while (p != sentinel) {
        if (p->key == key) {
            p->next->prev = p->prev;
            p->prev->next = p->next;
            GMemory::Free(p);
            break;
        }
        p = p->prev;
    }
    lock.Unlock();
}
