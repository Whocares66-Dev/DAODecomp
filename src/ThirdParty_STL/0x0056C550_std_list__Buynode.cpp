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

namespace Math { struct Vector4f { int d[4];   bool operator==(const Vector4f& o) const { return d[0] == o.d[0]; } bool operator<(const Vector4f& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0056C550 std::list<std::pair<std::basic_string<wchar_t>,std::vector<Math::Vector4f>>>::_Buynode
template class std::list<std::pair<std::wstring,std::vector<Math::Vector4f> > >;
