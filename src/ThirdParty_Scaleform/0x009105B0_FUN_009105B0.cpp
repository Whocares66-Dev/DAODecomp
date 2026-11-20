// Dispatches message 0x11 to the listener at +0x14 of the object at +0x18 of (param - 0x1c).
struct Listener {
    virtual void vf0();
    virtual void OnMessage(int msg, int arg, void* args);
};
struct Inner { char pad[0x14]; Listener* listener; };
struct Outer { char pad[0x18]; Inner* inner; };

// FUNCTION: 0x009105B0
void FUN_009105B0(char* p, int a, int b)
{
    Outer* o = p ? (Outer*)(p - 0x1c) : 0;
    Listener* l = o->inner->listener;
    if (l)
        l->OnMessage(0x11, a, &b);
}
