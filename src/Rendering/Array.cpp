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

// FUNCTION: 0x0053E370
template <> Array<Vector3>::~Array()
{
    if (data != 0)
    {
        ::operator delete(data);
    }
}

// FUNCTION: 0x0053F150
template <> void Array<Vector3f>::SetCapacity(unsigned int n)
{
    Vector3f *old = data;
    capacity = n;
    data = new Vector3f[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        data[i].simd = old[i].simd;
    }
    if (old != 0)
    {
        ::operator delete(old);
    }
}

// FUNCTION: 0x0053F220
template <> Array<Vector3>::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}

// FUNCTION: 0x0053F250
template <> void Array<Vector3>::SetSize(unsigned int n)
{
    if (n == 0)
    {
        if (data != 0)
        {
            delete[] data;
            data = 0;
            capacity = 0;
            size = 0;
            return;
        }
    }
    else if (n > capacity)
    {
        SetCapacity(n);
    }
    size = n;
}

template <> void Array<Splat>::SetSize(unsigned int n);

template <> Array<Splat>::Array(unsigned int n);

template <> void Array<Vector3f>::SetSize(unsigned int n);

} // namespace GraphicsStructures
template <> void GraphicsStructures::Array<Math::Vector4f>::SetCapacity(unsigned int n)
{
    Math::Vector4f *old = data;
    capacity = n;
    data = reinterpret_cast<Math::Vector4f *>(new Vector3f[n]);
    for (unsigned int i = 0; i < size; ++i)
    {
        data[i].v = old[i].v;
    }
    if (old != 0)
    {
        ::operator delete(old);
    }
}

// FUNCTION: 0x0053F3D0
template <> GraphicsStructures::Array<Math::Vector4f>::Array(unsigned int initialCapacity)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (initialCapacity != 0)
    {
        SetCapacity(initialCapacity);
    }
}

namespace GraphicsStructures
{
// FUNCTION: 0x0053F400
template <> void Array<Vector3f>::SetSize(unsigned int n)
{
    if (n == 0)
    {
        if (data != 0)
        {
            delete[] data;
            data = 0;
            capacity = 0;
            size = 0;
            return;
        }
    }
    else if (n > capacity)
    {
        SetCapacity(n);
    }
    size = n;
}

} // namespace GraphicsStructures
template <> GraphicsStructures::Array<Math::Vector4f>::~Array()
{
    if (data != 0)
    {
        delete[] data;
    }
}

template <>
GraphicsStructures::Array<Math::PointUA4f> &GraphicsStructures::Array<Math::PointUA4f>::operator=(const Array &other);

namespace GraphicsStructures
{
template <> void Array<Splat>::SetCapacity(unsigned int n);

} // namespace GraphicsStructures
// FUNCTION: 0x0053FD60
template <> GraphicsStructures::Array<GraphicsStructures::Splat>::~Array()
{
    if (data)
        delete[] data;
}

namespace GraphicsStructures
{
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

// FUNCTION: 0x00540450
template <> Array<Splat>::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}

// FUNCTION: 0x00540480
template <> void Array<Splat>::SetSize(unsigned int n)
{
    if (n == 0)
    {
        if (data != 0)
        {
            delete[] data;
            data = 0;
            capacity = 0;
        }
    }
    else if (n > capacity)
    {
        SetCapacity(n);
    }
    size = n;
}

} // namespace GraphicsStructures
