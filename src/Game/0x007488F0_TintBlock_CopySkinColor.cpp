__forceinline void* operator new(unsigned int, void* p) throw(...) { return p; }

namespace Math {
struct VectorUA4f {
    float v[4];
    VectorUA4f(const VectorUA4f& src);
};
}

class TintBlock {
public:
    int pad0[10];
    float unk28;
    int pad1[3];
    float unk38;
    Math::VectorUA4f vec3c;
    int pad2[0x40 / 4 - 4];
    Math::VectorUA4f vec7c;
};

// FUNCTION: 0x007488F0
void __stdcall TintBlock_CopySkinColor(void* dst, void* src)
{
    TintBlock* d = (TintBlock*)dst;
    TintBlock* s = (TintBlock*)src;
    d->unk28 = s->unk28;
    d->unk38 = s->unk38;
    d->vec3c.Math::VectorUA4f::VectorUA4f(s->vec3c);
    d->vec7c.Math::VectorUA4f::VectorUA4f(s->vec7c);
}
