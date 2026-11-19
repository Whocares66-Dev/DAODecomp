__forceinline void* operator new(unsigned int, void* p) throw(...) { return p; }

namespace Math {
struct VectorUA4f {
    float v[4];
    VectorUA4f(const VectorUA4f& src);
};
}

class TintBlock {
public:
    int pad0[7];
    float unk1C;
    float unk20;
    float unk24;
    int pad1;
    float unk2C;
    float unk30;
    float unk34;
    int pad2[5];
    Math::VectorUA4f vec4c;
    Math::VectorUA4f vec5c;
    Math::VectorUA4f vec6c;
    int pad3[4];
    Math::VectorUA4f vec8c;
    Math::VectorUA4f vec9c;
    Math::VectorUA4f vecAc;
};

// FUNCTION: 0x00748930
void __stdcall TintBlock_CopyOtherColors(void* dst, void* src)
{
    TintBlock* d = (TintBlock*)dst;
    TintBlock* s = (TintBlock*)src;
    d->unk1C = s->unk1C;
    d->unk20 = s->unk20;
    d->unk24 = s->unk24;
    d->unk2C = s->unk2C;
    d->unk30 = s->unk30;
    d->unk34 = s->unk34;
    d->vec4c.Math::VectorUA4f::VectorUA4f(s->vec4c);
    d->vec8c.Math::VectorUA4f::VectorUA4f(s->vec8c);
    d->vec5c.Math::VectorUA4f::VectorUA4f(s->vec5c);
    d->vec9c.Math::VectorUA4f::VectorUA4f(s->vec9c);
    d->vec6c.Math::VectorUA4f::VectorUA4f(s->vec6c);
    d->vecAc.Math::VectorUA4f::VectorUA4f(s->vecAc);
}
