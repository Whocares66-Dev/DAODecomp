namespace std {
template <class T>
struct vector {
    void push_back(const T& v);
};
}

namespace Physics {
class NxShapeOwner {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual unsigned int GetShapeCount();
    virtual unsigned int* GetShapeList();
};

class PhysicsActor {
public:
    void AddShapesOf(void* nxActor);
private:
    int pad0[0x13];
public:
    std::vector<unsigned int> nxActors;
};
}

// FUNCTION: 0x0081FD90
void Physics::PhysicsActor::AddShapesOf(void* nxActor) {
    NxShapeOwner* owner = (NxShapeOwner*)nxActor;
    unsigned int count = owner->GetShapeCount();
    unsigned int* shapes = owner->GetShapeList();
    for (unsigned int i = 0; i < count; ++i) {
        unsigned int shape = shapes[i];
        nxActors.push_back(shape);
    }
}
