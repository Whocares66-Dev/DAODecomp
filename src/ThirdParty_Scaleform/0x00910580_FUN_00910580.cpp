// Dispatches message 0x10 to the listener reached through the adjusted object.
struct Listener {
    virtual void vf0();
    virtual void OnMessage(int msg, int arg, void* args);
};
struct Inner { char pad[0x14]; Listener* listener; };
struct Outer { char pad[0x18]; Inner* inner; };

// FUNCTION: 0x00910580
void FUN_00910580(char* p, int a, int b)
{
    Outer* o = p ? (Outer*)(p - 0x1c) : 0;
    Listener* l = o->inner->listener;
    if (l)
        l->OnMessage(0x10, a, &b);
}
