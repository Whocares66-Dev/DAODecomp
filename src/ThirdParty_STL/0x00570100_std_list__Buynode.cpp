#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
namespace Math { struct Vector4f { int a; }; }
template<class T> struct StringMap;
template<> struct StringMap<std::vector<Math::Vector4f> > { std::wstring w; int d[14]; bool operator==(const StringMap& o) const { return d[0] == o.d[0]; } bool operator<(const StringMap& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x00570100 std::list<std::pair<std::basic_string<wchar_t>,StringMap<std::vector<Math::Vector4f>>>>::_Buynode
template class std::list<std::pair<std::wstring,StringMap<std::vector<Math::Vector4f> > > >;

