class GWaitable;
class WaitHandlerList {
public:
    GWaitable** items;
    unsigned count;
    bool FUN_004174D0(void (*callback)(void*));
};

class GWaitable {
public:
    bool AddWaitHandler(void (*callback)(void*), void* context);
    void RemoveWaitHandler(void* callback, WaitHandlerList* context);
};

// Adds the callback to every waitable, rolling back earlier registrations on failure.
// FUNCTION: 0x004174D0
bool WaitHandlerList::FUN_004174D0(void (*callback)(void*)) {
    unsigned added = 0;
    if (count > 0) {
        do {
            if (!items[added]->AddWaitHandler(callback, this)) {
                while (added > 0) {
                    --added;
                    items[added]->RemoveWaitHandler((void*)callback, this);
                }
                return false;
            }
            ++added;
        } while (added < count);
    }
    return true;
}
