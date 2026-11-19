struct PhysicsActorStandIn {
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
    virtual short GetControllerKind();
    void* controllerUser;
};

class Physics {
public:
    static void* __cdecl GetControllerUser(void* actor);
};

// FUNCTION: 0x0081C490
void* __cdecl Physics::GetControllerUser(void* actor)
{
    PhysicsActorStandIn* a = (PhysicsActorStandIn*)actor;
    if (a != 0 && a->controllerUser != 0) {
        if (a->GetControllerKind() == 4) {
            return a->controllerUser;
        }
    }
    return 0;
}
