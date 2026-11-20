#include <string.h>
class GLock { public: void Lock(); void Unlock(); };
struct WaitHandler { void (*callback)(void*); void* context; };
struct HandlerList { WaitHandler* data; unsigned count; void FUN_004172D0(int); };
struct HandlerStorage { int unk0; HandlerList handlers; int unkC; GLock lock; };
class GWaitable { public: int unk0, unk4, unk8, unkC; HandlerStorage* handlers; bool RemoveWaitHandler(void (*callback)(void*), void* context); };
// FUNCTION: 0x00417420
bool GWaitable::RemoveWaitHandler(void (*callback)(void*), void* context)
{
    if (!handlers) return false;
    GLock* lock = &handlers->lock;
    bool found = false;
    lock->Lock();
    HandlerStorage* current = handlers;
    for (unsigned i = 0; i < current->handlers.count; ++i) {
        if (current->handlers.data[i].callback == callback && current->handlers.data[i].context == context) {
            HandlerList* list = &current->handlers;
            if (list->count == 1) list->FUN_004172D0(0);
            else {
                WaitHandler* dst = list->data + i;
                memmove(dst, dst + 1, (list->count - i - 1) * sizeof(WaitHandler));
                --list->count;
            }
            found = true;
            break;
        }
    }
    lock->Unlock();
    return found;
}

