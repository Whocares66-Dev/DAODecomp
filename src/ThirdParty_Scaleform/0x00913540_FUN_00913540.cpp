struct GLock { void Lock(); void Unlock(); };
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
inline void* operator new(unsigned int size) { return GMemory::Alloc(size); }
struct ListNode { ListNode* next; ListNode* prev; int value; ListNode(int v) : value(v) {} };
// Inserts an allocated node into the object's linked list under its lock.
// FUNCTION: 0x00913540
void __fastcall FUN_00913540(char* self, void*, int value)
{
    GLock* lock = (GLock*)(self + 0x2c);
    lock->Lock();
    ListNode* node = new ListNode(value);
    ListNode* head = (ListNode*)(self + 0x24);
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
    lock->Unlock();
}
