#pragma once
namespace Math {
class CollisionOutputParameter {
public:
    virtual ~CollisionOutputParameter();
    virtual void Reset();
    void* operator=(void* src);
    CollisionOutputParameter(void* src);
    volatile int unk4;
    union { float f8; volatile float unk8; };
    union { float fC; volatile float unkC; };
    union { float f10; volatile float unk10; };
    union { float f14; volatile float unk14; };
    union { float f18; volatile float unk18; };
    union { float f1C; volatile float unk1C; };
    union { int i20; volatile int unk20; };
    union { int i24; volatile int unk24; };
    union { int i28; volatile int unk28; };
    union { int i2C; volatile int unk2C; };
    union { float f30; volatile float unk30; };
    union { int i34; volatile int unk34; };
    union { int i38; volatile int unk38; };
    union { int i3C; volatile int unk3C; };
};
}
