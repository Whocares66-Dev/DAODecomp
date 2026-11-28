#include "GraphicsStructures/AgeMapKey.h"
struct ArgumentStorage
{
    void *address;
    ArgumentStorage(void *p) : address(p)
    {
    }
};
__forceinline void *operator new(size_t, ArgumentStorage storage)
{
    return storage.address;
}

// The callee destroys the by-value element; construct it directly in its
// argument slot.
template <class T> struct ValueArgument
{
    __declspec(align(4)) unsigned char storage[sizeof(T)];
    __forceinline ValueArgument()
    {
        __assume(this != 0);
        ::new (ArgumentStorage(storage)) T;
    }
    ValueArgument(const ValueArgument &);
};

namespace std
{
template <class T> class vector
{
    int pad;
    T *first, *last, *end;

  public:
    vector() : first(0), last(0), end(0)
    {
    }
    ~vector();
    void resize(unsigned int n, ValueArgument<T> v = ValueArgument<T>());
};
} // namespace std

namespace ECBase
{
typedef std::vector<GraphicsStructures::AgeMapKey> DynBase;
class ECDynArray : public DynBase
{
  public:
    ECDynArray(unsigned int count);
};
} // namespace ECBase

// FUNCTION: 0x005419A0
ECBase::ECDynArray::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        resize(count);
    }
}
