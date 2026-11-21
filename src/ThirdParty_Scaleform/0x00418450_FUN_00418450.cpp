#include <windows.h>
struct WaitNode { HANDLE event; WaitNode* next; int unk8; };
struct Node { int unk0; Node* previous; Node* next; };
struct GListNode;
struct GLock { void Lock(); void Unlock(); };
struct List { int pad[6]; Node* head; Node* tail; void FUN_00418390(Node*); };
void List::FUN_00418390(Node* node) {
 if (tail) { node->next = tail; tail->previous = node; node->previous = 0; tail = node; }
 else { node->next = 0; node->previous = 0; head = node; tail = node; }
}
struct GListOwner { void Remove(GListNode*); };
struct GWaitable { void CallWaitHandlers(); };
struct GMutexImpl { HANDLE handle; bool unk4; unsigned unk8; };
struct GMutex { char pad0[0x18]; GMutexImpl* impl; void Lock(); };
struct WaitPool {
    WaitNode* FUN_00418320();
    void FUN_00418360(WaitNode*);
    bool FUN_00418450(GMutex*, DWORD);
};
// Releases the mutex while waiting on a pooled event, then reacquires it.
// FUNCTION: 0x00418450
bool WaitPool::FUN_00418450(GMutex* mutex, DWORD timeout) {
    GMutex* m = mutex;
    volatile bool result = false;
    unsigned count = m->impl->unk8;
    unsigned originalCount = count;
    if (!count) return false;
    ((GLock*)this)->Lock();
    WaitNode* node = FUN_00418320();
    ((List*)this)->FUN_00418390((Node*)node);
    ((GLock*)this)->Unlock();
    GMutexImpl* impl = m->impl;
    bool kind = impl->unk4;
    impl->unk8 = 0;
    if (kind) {
        for (; count > 0; --count) ReleaseMutex(m->impl->handle);
    } else {
        ReleaseSemaphore(m->impl->handle, 1, 0);
    }
    ((GWaitable*)m)->CallWaitHandlers();
    if (timeout == INFINITE) timeout = INFINITE;
    DWORD wait = WaitForSingleObject(node->event, timeout);
    ((GLock*)this)->Lock();
    if (wait == 0 || wait == 0x80) result = true;
    else ((GListOwner*)this)->Remove((GListNode*)node);
    FUN_00418360(node);
    ((GLock*)this)->Unlock();
    for (; originalCount > 0; --originalCount) m->Lock();
    return result;
}



