#include "Math/Vector4f.h"
#include <functional>
namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    ~wstring();
};
template <class T> class vector
{
  public:
    int pad[4];
    vector(unsigned int count);
    ~vector();
};
} // namespace std

namespace stdext
{
struct hash_alloc
{
    hash_alloc()
    {
    }
};
struct hash_compare : std::less<unsigned>, hash_alloc
{
    hash_compare()
    {
    }
};
template <class K, class V> class hash_map
{
  public:
    int pad[10];
    hash_map(const hash_compare &traits = hash_compare(), const hash_alloc &alloc = hash_compare());
    ~hash_map();
};
} // namespace stdext

template <class T> class StringMap
{
  public:
    stdext::hash_map<std::wstring, T> map;
    std::wstring name;
    T defaultValue;
    StringMap(const StringMap &other);
    StringMap(T value);
    ~StringMap();
};

typedef StringMap<std::vector<Math::Vector4f> > Inner;
typedef StringMap<Inner> Outer;

// FUNCTION: 0x005703C0
template <> StringMap<Inner>::StringMap(Inner value) : map(), defaultValue(value)
{
}
