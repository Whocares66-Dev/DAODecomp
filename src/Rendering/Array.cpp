#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/Array.h"
#include "ECMemory/ECMemory.h"
#include "GraphicsStructures/MeshParticle.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "GraphicsStructures/Splat.h"
#include "GraphicsStructures/SpriteParticle.h"
#include "Math/Point4f.h"
#include "Math/PointUA4f.h"
#include "Math/Vector3f.h"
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
            ECMemory::Free(data);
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

template <> Array<Math::PointUA4f>::Array(unsigned int n);

template <> Array<Vector3f> &Array<Vector3f>::operator=(const Array &other);

template <> void Array<Array<Math::Point4f> >::PushBack(const Array<Math::Point4f> &value);

template <> void Array<Math::Point4f>::PushBack(const Math::Point4f &value);

template <> void Array<MeshParticle>::SetSize(unsigned int n);

template <> Array<MeshParticle>::Array(unsigned int n);

template <> void Array<MeshParticle>::SetCapacity(unsigned int n);

template <> Array<MeshParticle>::~Array();

template <> MeshParticle &Array<MeshParticle>::operator[](unsigned int index);

template <> Array<Array<Math::Point4f> >::Array(unsigned int n);

template <> void Array<Array<Math::Point4f> >::SetCapacity(unsigned int n);

template <> Array<Math::Point4f>::Array(unsigned int n);

template <> void Array<Math::Point4f>::SetCapacity(unsigned int n);

template <> Array<Math::Point4f> &Array<Math::Point4f>::operator=(const Array &other);

template <> void Array<Vector3f>::PushBack(const Vector3f &value);

template <> void Array<SpriteParticle>::SetSize(unsigned int n);

template <> Array<SpriteParticle>::Array(unsigned int n);

template <> void Array<PhysicsSpriteParticle>::SetSize(unsigned int n);

template <> Array<PhysicsSpriteParticle>::Array(unsigned int n);

template <> void Array<SpriteParticle>::SetCapacity(unsigned int n);

template <> void Array<PhysicsSpriteParticle>::SetCapacity(unsigned int n);

template <> Array<PhysicsSpriteParticle>::~Array();

template <> Array<SpriteParticle>::~Array();

template <> PhysicsSpriteParticle &Array<PhysicsSpriteParticle>::operator[](unsigned int index);

template <> SpriteParticle &Array<SpriteParticle>::operator[](unsigned int index);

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
            ECMemory::Free(data);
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

template <> void GraphicsStructures::Array<Math::PointUA4f>::SetCapacity(unsigned int n);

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

// FUNCTION: 0x005502B0
template <> SpriteParticle &Array<SpriteParticle>::operator[](unsigned int index)
{
    return data[index];
}

// FUNCTION: 0x005502C0
template <> PhysicsSpriteParticle &Array<PhysicsSpriteParticle>::operator[](unsigned int index)
{
    return data[index];
}

// FUNCTION: 0x00550500
template <> Array<SpriteParticle>::~Array()
{
    if (data != 0)
    {
        delete[] data;
    }
}

// FUNCTION: 0x00550530
template <> Array<PhysicsSpriteParticle>::~Array()
{
    delete[] data;
}

// FUNCTION: 0x00550560
template <> void Array<PhysicsSpriteParticle>::SetCapacity(unsigned int n)
{
    PhysicsSpriteParticle *old = data;
    capacity = n;
    data = new PhysicsSpriteParticle[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        data[i].CopyActorFrom(&old[i]);
    }
    if (old != 0)
    {
        delete[] old;
    }
}

// FUNCTION: 0x00551FC0
template <> void Array<SpriteParticle>::SetCapacity(unsigned int n)
{
    unsigned int i;
    SpriteParticle *old = data;
    capacity = n;
    data = new SpriteParticle[n];
    for (i = 0; i < size; ++i)
    {
        const SpriteParticle *source = &old[i];
        SpriteParticle *dest = &data[i];
        dest->position = source->position;
        dest->velocity = source->velocity;
        dest->age = source->age;
        dest->inverseLife = source->inverseLife;
        dest->scale = source->scale;
        dest->rotationSpeed = source->rotationSpeed;
        dest->flipbookPosition = source->flipbookPosition;
        for (unsigned int axis = 0; axis < 3; ++axis)
        {
            dest->axes[axis] = source->axes[axis];
        }
        dest->roll = source->roll;
        dest->movementSpreadDisabled = source->movementSpreadDisabled;
        dest->touchedWorld = source->touchedWorld;
    }
    if (old != 0)
    {
        delete[] old;
    }
}

// FUNCTION: 0x00552150
template <> Array<PhysicsSpriteParticle>::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}

// FUNCTION: 0x00552180
template <> void Array<PhysicsSpriteParticle>::SetSize(unsigned int n)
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

// FUNCTION: 0x005527B0
template <> Array<SpriteParticle>::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}

// FUNCTION: 0x005527E0
template <> void Array<SpriteParticle>::SetSize(unsigned int n)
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

// FUNCTION: 0x00572830
template <> void Array<Vector3f>::PushBack(const Vector3f &value)
{
    if (size == capacity)
    {
        unsigned int cap = capacity;
        double next;
        if (cap != 0)
        {
            float count = static_cast<float>(cap);
            next = count * 1.414f;
        }
        else
        {
            next = 16.0;
        }
        SetCapacity(static_cast<unsigned int>(next));
    }
    Vector3f *slot = data + size;
    ++size;
    slot->simd = value.simd;
}

// FUNCTION: 0x005728C0
template <> Array<Math::Point4f> &Array<Math::Point4f>::operator=(const Array &other)
{
    size = other.size;
    capacity = other.capacity;
    if (data != 0)
    {
        delete[] data;
    }
    memcpy((void *)(data = new Math::Point4f[other.capacity]), other.data, size * sizeof(*data));
    return *this;
}

// FUNCTION: 0x00572980
template <> void Array<Math::Point4f>::SetCapacity(unsigned int n)
{
    Math::Point4f *old = data;
    capacity = n;
    data = new Math::Point4f[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        Math::Point4f *dest = &data[i];
        Math::Point4f *source = &old[i];
        if (dest != source)
        {
            *dest = *source;
        }
    }
    if (old != 0)
    {
        ::operator delete(old);
    }
}

// FUNCTION: 0x00573220
template <> Array<Math::Point4f>::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}

// FUNCTION: 0x005735F0
template <> void Array<Array<Math::Point4f> >::SetCapacity(unsigned int n)
{
    Array<Math::Point4f> *old = data;
    capacity = n;
    data = new Array<Math::Point4f>[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        data[i] = old[i];
    }
    if (old != 0)
    {
        delete[] old;
    }
}

// FUNCTION: 0x00573F20
template <> Array<Array<Math::Point4f> >::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}

// FUNCTION: 0x00583300
template <> MeshParticle &Array<MeshParticle>::operator[](unsigned int index)
{
    return data[index];
}

// FUNCTION: 0x00583310
template <> Array<MeshParticle>::~Array()
{
    if (data != 0)
    {
        delete[] data;
    }
}

// FUNCTION: 0x00583500
template <> void Array<MeshParticle>::SetCapacity(unsigned int n)
{
    MeshParticle *old = data;
    capacity = n;
    data = new MeshParticle[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        MeshParticle &dest = data[i];
        const MeshParticle &source = old[i];
        dest.position.v = source.position.v;
        dest.velocity.v = source.velocity.v;
        dest.age = source.age;
        dest.inverseLife = source.inverseLife;
        dest.scale = source.scale;
        dest.rotationSpeed = source.rotationSpeed;
        dest.flipbookPosition = source.flipbookPosition;
        dest.spinAxis.v = source.spinAxis.v;
        dest.spinAngle = source.spinAngle;
        dest.movementSpreadDisabled = source.movementSpreadDisabled;
    }
    if (old != 0)
    {
        delete[] old;
    }
}

// FUNCTION: 0x00583C80
template <> Array<MeshParticle>::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}

// FUNCTION: 0x00583CB0
template <> void Array<MeshParticle>::SetSize(unsigned int n)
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

// FUNCTION: 0x0086A180
template <> void Array<Math::Point4f>::PushBack(const Math::Point4f &value)
{
    if (size == capacity)
    {
        unsigned int cap = capacity;
        double next;
        if (cap != 0)
        {
            float count = static_cast<float>(cap);
            next = count * 1.4140000343322754;
        }
        else
        {
            next = 16.0;
        }
        SetCapacity(static_cast<unsigned int>(next));
    }
    Math::Point4f *slot = data + size;
    ++size;
    if (slot != &value)
    {
        *slot = value;
    }
}

// FUNCTION: 0x0086B220
template <> void Array<Array<Math::Point4f> >::PushBack(const Array<Math::Point4f> &value)
{
    if (size == capacity)
    {
        unsigned int cap = capacity;
        double next;
        if (cap != 0)
        {
            float count = static_cast<float>(cap);
            next = count * 1.414f;
        }
        else
        {
            next = 16.0;
        }
        SetCapacity(static_cast<unsigned int>(next));
    }
    Array<Math::Point4f> *slot = data + size;
    ++size;
    *slot = value;
}

// FUNCTION: 0x00A59E50
template <> Array<Vector3f> &Array<Vector3f>::operator=(const Array &other)
{
    size = other.size;
    capacity = other.capacity;
    if (data != 0)
    {
        delete[] data;
    }
    memcpy((void *)(data = new Vector3f[other.capacity]), other.data, size * sizeof(*data));
    return *this;
}

} // namespace GraphicsStructures
// From src/Rendering/0x00A59FB0_GraphicsStructures_Array_SetCapacity.cpp
// FUNCTION: 0x00A59FB0
template <> void GraphicsStructures::Array<Math::PointUA4f>::SetCapacity(unsigned int n)
{
    Math::PointUA4f *old = data;
    capacity = n;
    data = new Math::PointUA4f[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        float *d = &data[i].x;
        float *s = &old[i].x;
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
    }
    if (old != 0)
    {
        delete[] old;
    }
}

// From src/Rendering/0x00A5A140_GraphicsStructures_Array_operator.cpp
// FUNCTION: 0x00A5A140
template <>
GraphicsStructures::Array<Math::PointUA4f> &GraphicsStructures::Array<Math::PointUA4f>::operator=(const Array &other)
{
    size = other.size;
    capacity = other.capacity;
    if (data != 0)
    {
        delete[] data;
    }
    data = new Math::PointUA4f[other.capacity];
    memcpy((void *)data, other.data, size << 4);
    return *this;
}

namespace GraphicsStructures
{
// FUNCTION: 0x00A5A860
template <> Array<Math::PointUA4f>::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}

} // namespace GraphicsStructures
