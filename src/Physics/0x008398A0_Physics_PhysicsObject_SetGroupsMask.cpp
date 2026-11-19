namespace Core {
class VectorRangeBase {
public:
    void GetVectorRange(void** outBegin, void** outEnd);
};
}

namespace Physics {

class PhysicsCloth {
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
    virtual void vf58();
    virtual void vf5C();
    virtual void SetGroupsMask(unsigned int mask);
};

class PhysicsObject {
public:
    virtual ~PhysicsObject();
    int unk4;
    Core::VectorRangeBase footprint;
    char pad9[0xf];
    PhysicsCloth* cloths[4];
    void SetGroupsMask(unsigned int mask);
};

}

// FUNCTION: 0x008398A0
void Physics::PhysicsObject::SetGroupsMask(unsigned int mask)
{
    Physics::PhysicsCloth** begin;
    Physics::PhysicsCloth** end;
    footprint.GetVectorRange((void**)&begin, (void**)&end);
    Physics::PhysicsCloth** it = begin;
    Physics::PhysicsCloth** last = end;
    for (; it != last; ++it)
        (*it)->SetGroupsMask(mask);
}
