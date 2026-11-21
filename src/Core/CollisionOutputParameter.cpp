#include "../../include/Math/CollisionOutputParameter.h"

// From src/Core/0x00538140_Math_CollisionOutputParameter_operator.cpp
// FUNCTION: 0x00538140
void* Math::CollisionOutputParameter::operator=(void* src)
{
    Math::CollisionOutputParameter* s = (Math::CollisionOutputParameter*)src;
    unk4 = s->unk4;
    f8 = s->f8;
    fC = s->fC;
    f10 = s->f10;
    f14 = s->f14;
    f18 = s->f18;
    f1C = s->f1C;
    i20 = s->i20;
    i24 = s->i24;
    i28 = s->i28;
    i2C = s->i2C;
    f30 = s->f30;
    i34 = s->i34;
    i38 = s->i38;
    i3C = s->i3C;
    return this;
}

// From src/Core/0x00538330_Math_CollisionOutputParameter_Reset.cpp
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

// From src/Core/0x00538820_Math_CollisionOutputParameter_CollisionOutputParameter.cpp
// FUNCTION: 0x00538820
Math::CollisionOutputParameter::CollisionOutputParameter(void* src)
{
    Math::CollisionOutputParameter* s = (Math::CollisionOutputParameter*)src;
    unk4 = s->unk4;
    f8 = s->f8;
    fC = s->fC;
    f10 = s->f10;
    f14 = s->f14;
    f18 = s->f18;
    f1C = s->f1C;
    i20 = s->i20;
    i24 = s->i24;
    i28 = s->i28;
    i2C = s->i2C;
    f30 = s->f30;
    i34 = s->i34;
    i38 = s->i38;
    i3C = s->i3C;
}

// From src/Core/0x0069F740_Math_CollisionOutputParameter_CollisionOutputParameter.cpp
// FUNCTION: 0x0069F740
Math::CollisionOutputParameter::~CollisionOutputParameter() {}
