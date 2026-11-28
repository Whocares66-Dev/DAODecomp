#include <new>

namespace OC3Ent
{
namespace Face
{

void *__cdecl FxAlloc(unsigned);
void __cdecl FxFree(void *, unsigned);

class FxNamedObject
{
  public:
    FxNamedObject(const FxNamedObject &);
    virtual ~FxNamedObject();
    int unk04;
};

class FxBone : public FxNamedObject
{
  public:
    ~FxBone();
    struct
    {
        int x, y, z;
    } unk08;
    struct
    {
        int w, x, y, z;
    } unk14;
    struct
    {
        int x, y, z;
    } unk24;
};

struct FxEntry
{
    unsigned unk0;
    FxBone bone;
};

} // namespace Face
} // namespace OC3Ent

using OC3Ent::Face::FxEntry;
void FUN_00A18740(FxEntry *, const FxEntry *);

template <class T> class FxArrayBase
{
  public:
    T *data;
    unsigned capacity, size;

    FxArrayBase(unsigned n)
    {
        if (n == 0)
            data = 0;
        else
            data = (T *)OC3Ent::Face::FxAlloc(n * sizeof(T));
        capacity = n;
        size = 0;
    }

    ~FxArrayBase();
};

template <class T> FxArrayBase<T>::~FxArrayBase()
{
    T *end = data + size;
    for (T *p = data; p != end; ++p)
        if (p)
            p->~T();
    OC3Ent::Face::FxFree(data, capacity * sizeof(T));
    data = 0;
    size = 0;
    capacity = 0;
}

template <class T> __forceinline void Swap(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}

template <class T> class FxArray : public FxArrayBase<T>
{
  public:
    void FUN_00A18930(const T &);
};

// Appends a bone entry, growing and copying the backing storage when full.
// FUNCTION: 0x00A18930
template <> void FxArray<FxEntry>::FUN_00A18930(const FxEntry &value)
{
    if (size >= capacity)
    {
        unsigned n = capacity == 0 ? 1 : capacity * 2;
        FxArrayBase<FxEntry> temp(n);
        while (temp.size < size)
        {
            const FxEntry *source = data + temp.size;
            FxEntry *dest = temp.data + temp.size;
            new (dest) FxEntry(*source);
            ++temp.size;
        }
        FUN_00A18740(temp.data + temp.size, &value);
        ++temp.size;
        Swap(data, temp.data);
        Swap(capacity, temp.capacity);
        Swap(size, temp.size);
    }
    else
    {
        FUN_00A18740(data + size, &value);
        ++size;
    }
}
