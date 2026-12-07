#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/Array.h"
#include "ECMemory/ECMemory.h"
#include "GraphicsStructures/Splat.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include <string.h>
#include <xmmintrin.h>

void __cdecl operator delete(void *) throw();

namespace GraphicsStructures
{
// The header's generic SetCapacity compiles to different bytes for these two element types (their copy is written
// out member by member in the exe), so they keep a specialization.
// FUNCTION: 0x0053E0C0
template <> void Array<Vector3>::SetCapacity(unsigned int n)
{
    Vector3 *old = data;
    capacity = n;
    data = new Vector3[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        Vector3 *dest = &data[i];
        const Vector3 *source = &old[i];
        dest->x = source->x;
        dest->y = source->y;
        dest->z = source->z;
    }
    if (old != 0)
    {
        delete[] old;
    }
}

// FUNCTION: 0x0053FD90
template <> void Array<Splat>::SetCapacity(unsigned int n)
{
    Splat *old = data;
    capacity = n;
    data = new Splat[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        Splat *d = &data[i];
        Splat *s = &old[i];
        *reinterpret_cast<__m128 *>(&d->positionX) = *reinterpret_cast<const __m128 *>(&s->positionX);
        *reinterpret_cast<__m128 *>(&d->normalX) = *reinterpret_cast<const __m128 *>(&s->normalX);
        d->age = s->age;
        d->inverseLife = s->inverseLife;
        d->scaleX = s->scaleX;
        d->scaleY = s->scaleY;
        d->flipbookPosition = s->flipbookPosition;
        d->poolSlot = s->poolSlot;
    }
    if (old != 0)
    {
        delete[] old;
    }
}

// FUNCTION: 0x0053E370 GraphicsStructures::Array<Vector3>::~Array<Vector3>
template Array<Vector3>::~Array();

// FUNCTION: 0x0053F150 GraphicsStructures::Array<Vector3f>::SetCapacity
template void Array<Vector3f>::SetCapacity(unsigned int);

// FUNCTION: 0x0053F220 GraphicsStructures::Array<Vector3>::Array<Vector3>
template Array<Vector3>::Array(unsigned int);

// FUNCTION: 0x0053F250 GraphicsStructures::Array<Vector3>::SetSize
template void Array<Vector3>::SetSize(unsigned int);

// FUNCTION: 0x0053F3D0 GraphicsStructures::Array<Math::Vector4f>::Array<Math::Vector4f>
template Array<Math::Vector4f>::Array(unsigned int);

// FUNCTION: 0x0053F400 GraphicsStructures::Array<Vector3f>::SetSize
template void Array<Vector3f>::SetSize(unsigned int);

// FUNCTION: 0x0053FD60 GraphicsStructures::Array<Splat>::~Array<Splat>
template Array<Splat>::~Array();

// FUNCTION: 0x00540450 GraphicsStructures::Array<Splat>::Array<Splat>
template Array<Splat>::Array(unsigned int);

// FUNCTION: 0x00540480 GraphicsStructures::Array<Splat>::SetSize
template void Array<Splat>::SetSize(unsigned int);
} // namespace GraphicsStructures
