struct GFxRefObj {
    virtual void vf0();
    virtual void vf1(int arg);
};

struct GFxPair {
    GFxRefObj* obj;
    int val;
};

struct GFxImageResource {
    virtual void v0();
    virtual void v1();
    char pad[0x0C];
    GFxPair pair;
    GFxPair GetPair();
};

// Calls slot 1 on the held object, then returns the (object, value) pair by value.
// FUNCTION: 0x00913DD0
GFxPair GFxImageResource::GetPair()
{
    GFxRefObj* p = pair.obj;
    if (p)
        p->vf1(pair.val);
    return pair;
}
