class GWaitable;
class WaitHandlerList {
public:
    GWaitable** handlers;
    unsigned count;
    void FUN_00417520(void* handler);
};
class GWaitable { public: void RemoveWaitHandler(void* handler, WaitHandlerList* owner); };
// Removes a handler from every waitable in the list.
// FUNCTION: 0x00417520
void WaitHandlerList::FUN_00417520(void* handler) {
    for (unsigned i = 0; i < count; ++i)
        handlers[i]->RemoveWaitHandler(handler, this);
}
