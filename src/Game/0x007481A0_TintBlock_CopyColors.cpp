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
    Math::VectorUA4f colours[10];
};

// FUNCTION: 0x007481A0
void __stdcall TintBlock_CopyColors(void* dst, void* src)
{
    TintBlock* d = (TintBlock*)dst;
    TintBlock* s = (TintBlock*)src;
    d->colours[0].Math::VectorUA4f::VectorUA4f(s->colours[0]);
    d->colours[1].Math::VectorUA4f::VectorUA4f(s->colours[1]);
    d->colours[3].Math::VectorUA4f::VectorUA4f(s->colours[3]);
    d->colours[4].Math::VectorUA4f::VectorUA4f(s->colours[4]);
    d->colours[5].Math::VectorUA4f::VectorUA4f(s->colours[5]);
    d->colours[2].Math::VectorUA4f::VectorUA4f(s->colours[2]);
    d->colours[7].Math::VectorUA4f::VectorUA4f(s->colours[7]);
    d->colours[8].Math::VectorUA4f::VectorUA4f(s->colours[8]);
    d->colours[9].Math::VectorUA4f::VectorUA4f(s->colours[9]);
    d->colours[6].Math::VectorUA4f::VectorUA4f(s->colours[6]);
}
