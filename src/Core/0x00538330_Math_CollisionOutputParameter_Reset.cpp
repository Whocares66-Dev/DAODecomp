namespace Math {
class CollisionOutputParameter {
public:
    virtual ~CollisionOutputParameter() {}
    void Reset();
    volatile int unk4;
    volatile float unk8;
    volatile float unkC;
    volatile float unk10;
    volatile float unk14;
    volatile float unk18;
    volatile float unk1C;
    volatile int unk20;
    volatile int unk24;
    volatile int unk28;
    volatile int unk2C;
    volatile float unk30;
    volatile int unk34;
    volatile int unk38;
    volatile int unk3C;
};
}

// FUNCTION: 0x00538330
void Math::CollisionOutputParameter::Reset()
{
    float z = 0.0f;
    unk3C = 0;
    unk8 = z;
    unkC = z;
    unk10 = z;
    unk14 = z;
    unk18 = z;
    unk1C = 1.0f;
    unk20 = 0;
    unk24 = 0;
    unk30 = z;
    unk28 = -1;
    unk2C = 0;
    unk4 = 0;
    unk34 = -1;
    unk38 = -1;
}


