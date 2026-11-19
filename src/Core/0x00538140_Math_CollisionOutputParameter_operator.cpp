// Candidate for 0x00538140 Math::CollisionOutputParameter::operator=.

namespace Math {
struct CollisionOutputParameter {
    int unk0;
    int unk4;
    float f8;
    float fC;
    float f10;
    float f14;
    float f18;
    float f1C;
    int i20;
    int i24;
    int i28;
    int i2C;
    float f30;
    int i34;
    int i38;
    int i3C;
    void* operator=(void* src);
};
}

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
