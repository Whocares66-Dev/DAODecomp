#include <new>
#include <intrin.h>

namespace OC3Ent
{
namespace Face
{

void *__cdecl FxAlloc(unsigned int bytes);

class FxNamedObject
{
  public:
    FxNamedObject(const FxNamedObject &);
    virtual ~FxNamedObject();
    int unk4;
};

class FxBone : public FxNamedObject
{
  public:
    struct
    {
        int x, y, z;
    } unk8;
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
    int unk0;
    FxBone bone;
};

template <class T> class FxArrayBase
{
  public:
    T *volatile data;
    unsigned capacity, size;

    FxArrayBase(unsigned n)
    {
        if (n == 0)
            data = 0;
        else
            data = static_cast<T *>(FxAlloc(n * sizeof(T)));
        capacity = n;
        size = 0;
    }
    ~FxArrayBase();
};

template <class T> __forceinline void CopyAt(unsigned i, T *dest, const T &source)
{
    const T *src = &source;
    T *dst = dest + i;
    new (dst) T(*src);
}

template <class T> class FxArray : public FxArrayBase<T>
{
  public:
    void FUN_00A187F0(unsigned n);
};

// Reserves space for the requested number of bone entries, preserving existing
// entries.
// FUNCTION: 0x00A187F0
template <class T> void FxArray<T>::FUN_00A187F0(unsigned n)
{
    if (n > capacity)
    {
        FxArrayBase<T> temp(n);
        unsigned i = temp.size;
        while (i < size)
        {
            CopyAt(i, temp.data, data[i]);
            temp.size = i + 1;
            i = temp.size;
        }

        T *oldData = data;
        data = temp.data;
        temp.data = oldData;
        unsigned oldCapacity = capacity;
        static_cast<volatile unsigned &>(capacity) = n;
        static_cast<volatile unsigned &>(temp.capacity) = oldCapacity;
        unsigned oldSize = size;
        size = i;
        temp.size = oldSize;
    }
}

template class FxArray<FxEntry>;

} // namespace Face
} // namespace OC3Ent
