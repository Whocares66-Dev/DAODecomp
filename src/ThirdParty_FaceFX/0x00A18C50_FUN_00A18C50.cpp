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
    T *data;
    unsigned capacity, size;
    FxArrayBase(unsigned n)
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
// The exe's unwind action for this base is 0x00A187A0 (FxArray<FxMasterBonePose>::~FxArray).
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
};
// Copies an array of bone entries.
// FUNCTION: 0x00A18C50
template <class T> FxArray<T>::FxArray(const FxArray &other) : FxArrayBase<T>(other.size)
{
    while (size < other.size)
    {
        const T *source = other.data + size;
        T *dest = data + size;
        new (dest) T(*source);
        ++size;
    }
}
template class FxArray<FxEntry>;
} // namespace Face
} // namespace OC3Ent
