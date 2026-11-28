#include <new>
namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned);
void __cdecl FxFree(void *, unsigned);
class FxFaceGraphNodeUserProperty
{
    char pad[28];

  public:
    FxFaceGraphNodeUserProperty(const FxFaceGraphNodeUserProperty &);
    virtual ~FxFaceGraphNodeUserProperty();
};
template <class T> __forceinline T *allocate(unsigned n)
{
    if (n == 0)
        return 0;
    return (T *)FxAlloc(n * sizeof(T));
}
template <class T> class FxArray
{
    struct Storage
    {
        T *data;
        unsigned capacity, size;
        Storage(unsigned n) : data(allocate<T>(n)), capacity(n), size(0)
        {
        }
        ~Storage();
    } s;

  public:
    FxArray(const FxArray &other);
};
// The exe's unwind action for the storage is 0x00A140E0 (the same code as
// FxArray<FxFaceGraphNodeUserProperty>::Clear).
template <class T> FxArray<T>::Storage::~Storage()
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
template <class T> __forceinline void construct(T *p, const T &v)
{
    new (p) T(v);
}
template <class T> FxArray<T>::FxArray(const FxArray &other) : s(other.s.size)
{
    while (s.size < other.s.size)
    {
        construct(s.data + s.size, other.s.data[s.size]);
        ++s.size;
    }
}
} // namespace Face
} // namespace OC3Ent
// Copies the elements of a property array into newly allocated storage.
// FUNCTION: 0x00A1A7D0 OC3Ent::Face::FxArray<OC3Ent::Face::FxFaceGraphNodeUserProperty>::FxArray
template class OC3Ent::Face::FxArray<OC3Ent::Face::FxFaceGraphNodeUserProperty>;
