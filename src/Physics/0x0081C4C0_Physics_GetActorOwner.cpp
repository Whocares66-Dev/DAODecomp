class ActorLink {
public:
    int unk0;
    void* owner4;
};

class PhysicsObject {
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
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual short vf58();
    ActorLink* link4;
};

class Physics {
public:
    static void* __cdecl GetActorOwner(PhysicsObject* obj);
};

// FUNCTION: 0x0081C4C0
void* __cdecl Physics::GetActorOwner(PhysicsObject* obj)
{
    if (obj != 0 && obj->link4 != 0) {
        if (obj->vf58() != 4) {
            return obj->link4->owner4;
        }
    }
    return 0;
}
