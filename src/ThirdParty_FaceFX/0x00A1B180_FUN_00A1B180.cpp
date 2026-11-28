#include <new>
namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned);
}
} // namespace OC3Ent
struct ArrayLike
{
    float *ptr;
    int pad;
    unsigned size;
};
struct Destination
{
    float *ptr;
    unsigned size;
    unsigned used;
    Destination *Copy(const ArrayLike *);
    Destination(const Destination &x)
    {
        Copy((const ArrayLike *)&x);
    }
    ~Destination();
};
struct Element
{
    int a, b;
    Destination data;
    Element(const Element &x) : a(x.a), b(x.b), data(x.data)
    {
    }
};
struct Storage
{
    Element *ptr;
    unsigned capacity, used;
    Storage(unsigned count)
    {
        Element *data;
        if (count == 0)
            data = 0;
        else
            data = (Element *)OC3Ent::Face::FxAlloc(count * sizeof(Element));
        ptr = data;
        capacity = count;
        used = 0;
    }
    ~Storage();
};
struct FxArray
{
    Storage storage;
    FxArray(const FxArray &);
};
// Allocates and copies an array of elements.
// FUNCTION: 0x00A1B180
FxArray::FxArray(const FxArray &src) : storage(src.storage.used)
{
    for (; storage.used < src.storage.used;)
    {
        Element *in = src.storage.ptr + storage.used;
        Element *out = storage.ptr + storage.used;
        new (out) Element(*in);
        ++storage.used;
    }
}
