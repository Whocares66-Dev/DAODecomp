#include <new>
namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned);
void __cdecl FxFree(void *, unsigned);
class FxAnimCurve
{
  public:
    int pad[7];
    FxAnimCurve(const FxAnimCurve *);
    virtual ~FxAnimCurve();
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
// The exe's unwind action for this base is 0x00A140E0 (identical code shared
// with FxArray<FxFaceGraphNodeUserProperty>::Clear).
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
    FxArray(const FxArray &other);
};
template <class T> __forceinline void construct(T *dest, const T *src)
{
    new (dest) T(src);
}
// Copies an array of animation curves.
// FUNCTION: 0x00A0C9E0
template <> FxArray<FxAnimCurve>::FxArray(const FxArray &other) : FxArrayBase<FxAnimCurve>(other.size)
{
    while (size < other.size)
    {
        construct(data + size, other.data + size);
        ++size;
    }
}
} // namespace Face
} // namespace OC3Ent
