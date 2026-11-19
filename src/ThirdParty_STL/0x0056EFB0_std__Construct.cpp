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
template<> struct StringMap<std::vector<Math::Vector4f> > { std::wstring w; int d[11];   bool operator==(const StringMap<std::vector<Math::Vector4f> >& o) const { return d[0] == o.d[0]; } bool operator<(const StringMap<std::vector<Math::Vector4f> >& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0056EFB0 std::_Construct<std::pair<std::basic_string<wchar_t>,StringMap<std::vector<Math::Vector4f>>>*>
void* g_0_0 = (void*)(void(*)(std::pair<std::wstring,StringMap<std::vector<Math::Vector4f> > >*,const std::pair<std::wstring,StringMap<std::vector<Math::Vector4f> > >&))&std::_Construct<std::pair<std::wstring,StringMap<std::vector<Math::Vector4f> > >,std::pair<std::wstring,StringMap<std::vector<Math::Vector4f> > > >;
