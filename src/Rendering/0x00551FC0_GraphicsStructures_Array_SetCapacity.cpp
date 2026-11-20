#include <xmmintrin.h>

void* __cdecl operator_new(unsigned int size);

class ECMemory {
public:
    static void Free(void* p);
};

namespace GraphicsStructures {
class __declspec(align(16)) SpriteParticle {
public:
    SpriteParticle();
    ~SpriteParticle() {}
    __m128 v0;                // 0x00
    __m128 v1;                // 0x10
    float f20, f24, f28, f2c, f30;
    __m128 v40[3];            // 0x40
    float f70;                // 0x70
    unsigned char b74;        // 0x74
    unsigned char b75;        // 0x75
};

class Array {
public:
    void SetCapacity(unsigned int n);
    SpriteParticle* data;
    unsigned int size;
    unsigned int capacity;
};
}

// FUNCTION: 0x00551FC0
void GraphicsStructures::Array::SetCapacity(unsigned int n)
{
    unsigned int i;
    SpriteParticle* old = data;
    capacity = n;
    data = new SpriteParticle[n];
    for (i = 0; i < size; ++i) {
        SpriteParticle* s = &old[i];
        SpriteParticle* d = &data[i];
        d->v0 = s->v0; d->v1 = s->v1;
        d->f20 = s->f20; d->f24 = s->f24; d->f28 = s->f28; d->f2c = s->f2c; d->f30 = s->f30;
        for (int k = 0; k < 3; ++k) d->v40[k] = s->v40[k];
        d->f70 = s->f70; d->b74 = s->b74; d->b75 = s->b75;
    }
    if (old != 0) {
        delete[] old;
    }
}
