namespace Physics {
class ParticleShapeSource {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void** GetShape();
};

class PhysicsParticleActor {
public:
    int pad0[2];
    ParticleShapeSource* unk8;
    float* GetRandomPointInShape(float* out, void* shape);
    float* GetRandomPoint(float* out);
};
}

// FUNCTION: 0x0081A850
float* Physics::PhysicsParticleActor::GetRandomPoint(float* out)
{
    void** shape = unk8->GetShape();
    GetRandomPointInShape(out, *shape);
    return out;
}
