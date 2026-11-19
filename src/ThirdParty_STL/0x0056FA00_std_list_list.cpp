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
template<class T0> struct StringMap;
template<> struct StringMap<std::vector<Math::Vector4f> > { int d[18];   bool operator==(const StringMap<std::vector<Math::Vector4f> >& o) const { return d[0] == o.d[0]; } bool operator<(const StringMap<std::vector<Math::Vector4f> >& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0056FA00 std::list<std::pair<std::basic_string<wchar_t>,StringMap<std::vector<Math::Vector4f>>>>::~list
template class std::list<std::pair<std::wstring,StringMap<std::vector<Math::Vector4f> > > >;
