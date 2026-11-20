class GLock { public: void Lock(); void Unlock(); };
struct WaitHandler { void (*callback)(void*); void* context; };
struct HandlerList {
    WaitHandler* data;
    int count;
    void Resize(int count);
};
struct HandlerStorage {
    int unk0;
    HandlerList handlers;
    int unkC;
    GLock lock;
};
class GWaitable {
public:
    int unk0, unk4, unk8, unkC;
    HandlerStorage* pHandlers;
    bool AddWaitHandler(void (*callback)(void*), void* context);
};
// FUNCTION: 0x004173C0
bool GWaitable::AddWaitHandler(void (*callback)(void*), void* context)
{
    HandlerStorage* handlers = pHandlers;
    if (!handlers) return false;
    handlers->lock.Lock();
    HandlerStorage* current = pHandlers;
    HandlerList* list = &current->handlers;
    int count = list->count + 1;
    list->Resize(count);
    WaitHandler* item = list->data + count - 1;
    item->callback = callback;
    item->context = context;
    handlers->lock.Unlock();
    return true;
}
