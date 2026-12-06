#pragma once

namespace GraphicsStructures
{
// The engine's growable array: data, size, capacity (12 bytes). Layout from the
// constructor 0x0053F3D0 and SetSize/PushBack 0x0053F400/0x00572830. Its
// members are out of line in the exe.
template <class T> class Array
{
  public:
    explicit Array(unsigned int capacity = 0);
    // out of line (<Math::Point4f> 0x00573200): zeroes data, then operator= from
    // the other (0x005728C0)
    Array(const Array &other);
    ~Array();
    void SetCapacity(unsigned int capacity);
    void SetSize(unsigned int size);
    void PushBack(const T &value);
    T &operator[](unsigned int index);
    const T &operator[](unsigned int index) const;
    Array &operator=(const Array &other);
    unsigned int GetCapacity(); // out of line, folded (folded get dword 0x8 0x007B51E0)

    T *data;               // +0x0
    unsigned int size;     // +0x4
    unsigned int capacity; // +0x8
};

// 0x005728B0 for 16-byte elements, folded with the mutable overload.
template <class T> const T &Array<T>::operator[](unsigned int index) const
{
    return data[index];
}

template <class T> Array<T>::Array(unsigned int capacity)
{
    size = 0;
    this->capacity = 0;
    data = 0;
    if (capacity != 0)
    {
        SetCapacity(capacity);
    }
}

template <class T> Array<T>::~Array()
{
    if (data != 0)
    {
        delete[] data;
    }
}

template <class T> void Array<T>::SetCapacity(unsigned int capacity)
{
    T *old = data;
    this->capacity = capacity;
    data = new T[capacity];
    for (unsigned int i = 0; i < size; ++i)
    {
        data[i] = old[i];
    }
    if (old != 0)
    {
        delete[] old;
    }
}

template <class T> void Array<T>::SetSize(unsigned int size)
{
    if (size == 0)
    {
        if (data != 0)
        {
            delete[] data;
            data = 0;
            capacity = 0;
        }
    }
    else if (size > capacity)
    {
        SetCapacity(size);
    }
    this->size = size;
}

template <class T> T &Array<T>::operator[](unsigned int index)
{
    return data[index];
}

template <class T> unsigned int Array<T>::GetCapacity()
{
    return capacity;
}
} // namespace GraphicsStructures

struct Vector3;
struct Vector3f;
namespace Math
{
class Vector4f;
class Point4f;
class PointUA4f;
} // namespace Math

namespace GraphicsStructures
{
class Splat;
class SpriteParticle;
class PhysicsSpriteParticle;
class MeshParticle;

template <> Array<Vector3>::Array(unsigned int n);
template <> Array<Vector3>::~Array();
template <> void Array<Vector3>::SetCapacity(unsigned int n);
template <> void Array<Vector3>::SetSize(unsigned int n);
template <> Vector3 &Array<Vector3>::operator[](unsigned int index);

template <> inline __declspec(noinline) Array<Vector3f>::~Array() throw()
{
    if (data != 0)
    {
        ::operator delete(data);
    }
}
template <> void Array<Vector3f>::SetCapacity(unsigned int n);
template <> void Array<Vector3f>::SetSize(unsigned int n);

template <> Array<Splat>::Array(unsigned int n);
template <> Array<Splat>::~Array();
template <> void Array<Splat>::SetCapacity(unsigned int n);
template <> void Array<Splat>::SetSize(unsigned int n);
template <> Splat &Array<Splat>::operator[](unsigned int index);

template <> Array<SpriteParticle>::Array(unsigned int n);
template <> Array<SpriteParticle>::~Array();
template <> void Array<SpriteParticle>::SetCapacity(unsigned int n);
template <> void Array<SpriteParticle>::SetSize(unsigned int n);
template <> SpriteParticle &Array<SpriteParticle>::operator[](unsigned int index);

template <> Array<PhysicsSpriteParticle>::Array(unsigned int n);
template <> Array<PhysicsSpriteParticle>::~Array();
template <> void Array<PhysicsSpriteParticle>::SetCapacity(unsigned int n);
template <> void Array<PhysicsSpriteParticle>::SetSize(unsigned int n);
template <> PhysicsSpriteParticle &Array<PhysicsSpriteParticle>::operator[](unsigned int index);

template <> Array<MeshParticle>::Array(unsigned int n);
template <> Array<MeshParticle>::~Array();
template <> void Array<MeshParticle>::SetCapacity(unsigned int n);
template <> void Array<MeshParticle>::SetSize(unsigned int n);
template <> MeshParticle &Array<MeshParticle>::operator[](unsigned int index);

template <> Array<Math::Point4f>::Array(unsigned int n);
template <> void Array<Math::Point4f>::SetCapacity(unsigned int n);

template <> Array<Array<Math::Point4f> >::Array(unsigned int n);
template <> void Array<Array<Math::Point4f> >::SetCapacity(unsigned int n);

template <> Array<Math::PointUA4f>::Array(unsigned int n);
template <> Array<Math::PointUA4f>::~Array();
template <> void Array<Math::PointUA4f>::SetCapacity(unsigned int n);

template <> Array<Math::Vector4f>::Array(unsigned int initialCapacity);
template <> Array<Math::Vector4f>::~Array();
template <> void Array<Math::Vector4f>::SetCapacity(unsigned int n);
template <> Math::Vector4f &Array<Math::Vector4f>::operator[](unsigned int index);

template <> Array<Array<Math::Vector4f> >::~Array();
} // namespace GraphicsStructures
