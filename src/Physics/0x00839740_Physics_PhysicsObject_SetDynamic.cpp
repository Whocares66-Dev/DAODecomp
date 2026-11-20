void __cdecl _invalid_parameter_noinfo();

namespace Physics {

class PhysicsActor {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void SetKinematic(bool on);
    virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40();
    virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50();
    virtual void vf54(); virtual void vf58(); virtual void vf5C(); virtual void vf60();
    virtual void vf64(); virtual void vf68(); virtual void vf6C(); virtual void vf70();
    virtual void vf74(); virtual void vf78(); virtual void vf7C(); virtual int vf80();
};

struct PhysicsActorVec {
    int unk0;
    PhysicsActor** first;
    PhysicsActor** last;
    struct Iter {
        PhysicsActorVec* owner;
        PhysicsActor** ptr;
        __forceinline Iter(PhysicsActorVec* v, PhysicsActor** p) : owner(v), ptr(p) {}
        __forceinline Iter& operator-=(int n) {
            if (ptr - n > owner->last || ptr - n < owner->first) _invalid_parameter_noinfo();
            ptr -= n; return *this;
        }
        __forceinline Iter operator-(int n) const { Iter t = *this; t -= n; return t; }
        __forceinline PhysicsActor*& operator*() { if (ptr >= owner->last) _invalid_parameter_noinfo(); return *ptr; }
    };
};

class PhysicsObject {
public:
    int unk0;
    int unk4;
    PhysicsActorVec data;
    void SetDynamic();
};

}

// FUNCTION: 0x00839740
void Physics::PhysicsObject::SetDynamic()
{
    Physics::PhysicsActor** b;
    Physics::PhysicsActor** f = data.first;
    Physics::PhysicsActorVec* v = &data;
    if ((f == 0 ? 0 : v->last - f) != 0) {
        if (f > v->last) _invalid_parameter_noinfo();
        if (!(f < v->last)) _invalid_parameter_noinfo();
        b = f;
    } else {
        b = 0;
    }
    for (;;) {
        Physics::PhysicsActor** e;
        if ((v->first == 0 ? 0 : v->last - v->first) != 0) {
            Physics::PhysicsActor** end = v->last;
            if (v->first > end) _invalid_parameter_noinfo();
            Physics::PhysicsActorVec::Iter it(v, end);
            e = &*(it - 1) + 1;
        } else {
            e = 0;
        }
        if (b == e) break;
        if ((*b)->vf80() != 1) (*b)->SetKinematic(false);
        ++b;
    }
}
