#include <functional>
namespace std
{
class wstring
{
  public:
    wstring();
    wstring(const wstring &);
    ~wstring();
    int unk[7];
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
    int unk[10];
    hash_map(const hash_compare &traits = hash_compare(), const hash_alloc &alloc = hash_compare());
    ~hash_map();
};
} // namespace stdext
namespace Online
{
class NameValueMap
{
  public:
    NameValueMap(std::wstring arg);
    stdext::hash_map<std::wstring, std::wstring> map;
    std::wstring first;
    std::wstring second;
};
} // namespace Online
// FUNCTION: 0x00489200
Online::NameValueMap::NameValueMap(std::wstring arg) : map(), second(arg)
{
}
