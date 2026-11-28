#include <xmmintrin.h>
// The array ABI requires 16-byte alignment and an out-of-line destructor.
// Apply both requirements locally while taking the member layout from the
// header.
#define class class __declspec(align(16))
#define Splat()                                                                                                        \
    Splat();                                                                                                           \
    ~Splat()
#include "GraphicsStructures/Splat.h"
#undef Splat
#undef class

namespace GraphicsStructures
{
class Array
{
  public:
    Splat *data;
    unsigned int size;
    unsigned int capacity;
    void SetCapacity(unsigned int n);
};
} // namespace GraphicsStructures

// FUNCTION: 0x0053FD90
void GraphicsStructures::Array::SetCapacity(unsigned int n)
{
    Splat *old = data;
    capacity = n;
    data = new Splat[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        Splat *d = &data[i];
        Splat *s = &old[i];
        *reinterpret_cast<__m128 *>(&d->unk0) = *reinterpret_cast<const __m128 *>(&s->unk0);
        *reinterpret_cast<__m128 *>(&d->unk10) = *reinterpret_cast<const __m128 *>(&s->unk10);
        d->age = s->age;
        d->inverseLife = s->inverseLife;
        d->unk28 = s->unk28;
        d->unk2C = s->unk2C;
        d->unk30 = s->unk30;
        d->poolSlot = s->poolSlot;
    }
    if (old != 0)
    {
        delete[] old;
    }
}
