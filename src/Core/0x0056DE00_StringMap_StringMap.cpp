#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    ~wstring();
};
template <class T> struct allocator
{
    allocator() throw()
    {
    }
};
template <class T> class vector
{
  public:
    int pad[4];
    void _Tidy() throw();
    ~vector()
    {
        ((vector<void *> *)this)->_Tidy();
    }
};
} // namespace std
namespace ECBase
{
template <class T> struct ECDynArray
{
    int pad[4];
    ECDynArray(const ECDynArray &);
    ~ECDynArray();
};
} // namespace ECBase
namespace stdext
{
template <class T> struct hash_compare
{
    hash_compare()
    {
    }
};
template <class K, class V> struct hash_map
{
    int pad[10];
    __declspec(noinline) hash_map(const hash_compare<K> &, const std::allocator<V> &);
    ~hash_map();
};
} // namespace stdext
extern void UnknownCall();
template <class K, class V> stdext::hash_map<K, V>::hash_map(const hash_compare<K> &, const std::allocator<V> &)
{
    UnknownCall();
}
template <class T> struct StringMap
{
    stdext::hash_map<std::wstring, T> map;
    std::wstring name;
    ECBase::ECDynArray<Math::VectorUA4f> defaultValue;
    StringMap(T value);
};
// FUNCTION: 0x0056DE00
template <class T>
StringMap<T>::StringMap(T value)
    : map(stdext::hash_compare<std::wstring>(), std::allocator<T>()),
      defaultValue(*(ECBase::ECDynArray<Math::VectorUA4f> *)&value)
{
}
template class StringMap<std::vector<Math::Vector4f> >;
