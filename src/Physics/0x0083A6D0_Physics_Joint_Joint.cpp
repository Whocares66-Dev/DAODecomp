namespace Physics {
class IPhysicsJoint {
public:
    virtual ~IPhysicsJoint() {}
    virtual void GetActors() = 0;
    virtual void SetProperty() = 0;
};

class JointOwner {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual class JointBody* unk60();
};

class JointBody {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28(void* owner);
};

class Joint : public IPhysicsJoint {
public:
    virtual ~Joint();
    virtual void GetActors();
    virtual void SetProperty();
    JointOwner* field4;
};
}

// FUNCTION: 0x0083A6D0
Physics::Joint::~Joint()
{
    Physics::JointBody* body = field4->unk60();
    body->unk28(field4);
}
