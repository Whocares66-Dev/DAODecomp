#include <new>
namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void *, unsigned int);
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
    int unk8, unkC, unk10, unk14, unk18, unk1C, unk20;
    struct
    {
        int a, b, c;
    } unk24;
    FxBone(const FxBone &x)
        : FxNamedObject(x), unk8(x.unk8), unkC(x.unkC), unk10(x.unk10), unk14(x.unk14), unk18(x.unk18), unk1C(x.unk1C),
          unk20(x.unk20), unk24(x.unk24)
    {
    }
    virtual ~FxBone();
};
template <class T> struct FxArrayBase
{
    T *data;
    unsigned capacity, size;
    __forceinline FxArrayBase(unsigned n)
    {
        T *p;
        if (n == 0)
            p = 0;
        else
            p = (T *)FxAlloc(n * sizeof(T));
        data = p;
        capacity = n;
        size = 0;
    }
    ~FxArrayBase();
};
template <class T> __forceinline void CopyConstruct(T *p, const T &v)
{
    new (p) T(v);
}
// The exe's unwind action for this base is 0x00A14C00 (FxArray<FxBone>::~FxArray).
template <class T> FxArrayBase<T>::~FxArrayBase()
{
    T *end = data + size;
    for (T *element = data; element != end; ++element)
        if (element)
            element->~T();
    FxFree(data, capacity * sizeof(T));
    data = 0;
    size = 0;
    capacity = 0;
}
template <class T> class FxArray : public FxArrayBase<T>
{
  public:
    FxArray(const FxArray &);
    ~FxArray();
};
// Copies an array of bones into newly allocated storage.
// FUNCTION: 0x00A14DC0
template <> FxArray<FxBone>::FxArray(const FxArray<FxBone> &other) : FxArrayBase<FxBone>(other.size)
{
    while (size < other.size)
    {
        CopyConstruct(data + size, other.data[size]);
        ++size;
    }
}
} // namespace Face
} // namespace OC3Ent
