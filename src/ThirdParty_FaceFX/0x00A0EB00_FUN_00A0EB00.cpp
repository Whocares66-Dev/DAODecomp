#include "OC3Ent/Face/FxString.h"
#include <new>
#include <intrin.h>
#include <string.h>
namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned int);

}
} // namespace OC3Ent
struct FaceFXRefPtr
{
    void *ptr;
    FaceFXRefPtr(const FaceFXRefPtr &);
    ~FaceFXRefPtr();
};
namespace OC3Ent
{
namespace Face
{
struct FxFaceGraphNodeUserProperty
{
    FxString str;
    FaceFXRefPtr ref;
    __forceinline FxFaceGraphNodeUserProperty(const FxFaceGraphNodeUserProperty &o) : str(o.str), ref(o.ref)
    {
    }
    ~FxFaceGraphNodeUserProperty();
};
template <class T> struct FxArray
{
    T *data;
    unsigned capacity;
    unsigned size;
    __forceinline FxArray(unsigned oldCapacity, unsigned &n)
    {
        if (!oldCapacity)
        {
            n = 1;
            goto allocate;
        }
        n = oldCapacity * 2;
        if (!n)
        {
            data = 0;
            goto ready;
        }
    allocate:
        data = (T *)FxAlloc(n * sizeof(T));
    ready:
        capacity = n;
        size = 0;
    }
    ~FxArray();
    void FUN_00A0EB00(const T &);
};
void FxFree(void *, unsigned);
template <class T> __declspec(noinline) FxArray<T>::~FxArray()
{
    T *end = data + size;
    for (T *p = data; p != end; ++p)
        if (p)
            p->~T();
    FxFree(data, capacity * sizeof(T));
    data = 0;
    size = 0;
    capacity = 0;
}

} // namespace Face
} // namespace OC3Ent
__forceinline void CopyProperty(OC3Ent::Face::FxFaceGraphNodeUserProperty *dst,
                                const OC3Ent::Face::FxFaceGraphNodeUserProperty &src)
{
    new (dst) OC3Ent::Face::FxFaceGraphNodeUserProperty(src);
}
void FUN_00A13EB0_(OC3Ent::Face::FxFaceGraphNodeUserProperty *, const OC3Ent::Face::FxFaceGraphNodeUserProperty &);
// Appends a property, expanding the array when full.
// FUNCTION: 0x00A0EB00
template <>
void OC3Ent::Face::FxArray<OC3Ent::Face::FxFaceGraphNodeUserProperty>::FUN_00A0EB00(
    const FxFaceGraphNodeUserProperty &value)
{
    if (size >= capacity)
    {
        unsigned n;
        FxArray tmp(capacity, n);
        for (; tmp.size < size; ++tmp.size)
        {
            _ReadWriteBarrier();
            CopyProperty(&tmp.data[tmp.size], data[tmp.size]);
        }
        FUN_00A13EB0_(&tmp.data[tmp.size], value);
        FxFaceGraphNodeUserProperty *p = data;
        (FxFaceGraphNodeUserProperty *volatile &)data = tmp.data;
        (FxFaceGraphNodeUserProperty *volatile &)tmp.data = p;
        unsigned c = capacity;
        (unsigned volatile &)capacity = n;
        (unsigned volatile &)tmp.capacity = c;
        unsigned s = size;
        size = tmp.size + 1;
        tmp.size = s;
    }
    else
    {
        FUN_00A13EB0_(&data[size], value);
        ++size;
    }
}
