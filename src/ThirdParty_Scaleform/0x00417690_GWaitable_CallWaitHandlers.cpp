class GWaitable {
public:
    class HandlerArray {
    public:
        void CallWaitHandlers();
    };

    char pad0[0x10];
    HandlerArray* handlers;
    void CallWaitHandlers();
};

// FUNCTION: 0x00417690
void GWaitable::CallWaitHandlers()
{
    if (handlers != 0) {
        handlers->CallWaitHandlers();
    }
}
