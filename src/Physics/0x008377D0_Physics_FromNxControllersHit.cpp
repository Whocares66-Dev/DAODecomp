namespace Physics {
class NxControllerObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual int* GetHitValue();
};

struct NxControllersHitPair {
    NxControllerObject* first;
    NxControllerObject* second;
};
}

// FUNCTION: 0x008377D0
unsigned long long __cdecl FromNxControllersHit(void* hit)
{
    Physics::NxControllersHitPair* h = (Physics::NxControllersHitPair*)hit;
    int* a = h->first->GetHitValue();
    int* b = h->second->GetHitValue();
    union { unsigned long long v; struct { int lo; int hi; } s; } u;
    u.s.lo = *a;
    u.s.hi = *b;
    return u.v;
}
