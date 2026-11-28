#include "Math/Vector4f.h"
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
    int pad[6];
    vector(unsigned int count);
    ~vector();
};
} // namespace std

namespace stdext
{
template <class K, class V> class hash_map
{
  public:
    int pad[10];
    hash_map(const hash_map &other);
    ~hash_map();
};
} // namespace stdext

struct StringMap
{
    stdext::hash_map<std::wstring, std::vector<Math::Vector4f> > map;
    std::wstring name;
    std::vector<Math::Vector4f> defaultValue;
    StringMap(const StringMap &other);
    ~StringMap();
};

// FUNCTION: 0x0056EDF0
StringMap::StringMap(const StringMap &other) : map(other.map), defaultValue(0)
{
}
