#include <xmmintrin.h>

namespace GraphicsStructures {
class Splat {
public:
    Splat();
    ~Splat();
    __m128 v0;
    __m128 v1;
    float f20, f24, f28, f2c, f30;
    int pad34[3];
    int i40;
    int pad44[3];
};

class Array {
public:
    Splat* data;
    unsigned int size;
    unsigned int capacity;
    void SetCapacity(unsigned int n);
};
}

// FUNCTION: 0x0053FD90
void GraphicsStructures::Array::SetCapacity(unsigned int n)
{
    Splat* old = data;
    capacity = n;
    data = new Splat[n];
    for (unsigned int i = 0; i < size; ++i) {
        Splat* d = &data[i];
        Splat* s = &old[i];
        d->v0 = s->v0;
        d->v1 = s->v1;
        d->f20 = s->f20;
        d->f24 = s->f24;
        d->f28 = s->f28;
        d->f2c = s->f2c;
        d->f30 = s->f30;
        d->i40 = s->i40;
    }
    if (old != 0) {
        delete[] old;
    }
}
