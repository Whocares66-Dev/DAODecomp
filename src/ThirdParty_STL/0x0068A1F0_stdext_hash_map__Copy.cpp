#include <hash_map>
#include <string>
#include <vector>
namespace Math { struct Vector4f { float x, y, z, w; }; }
typedef std::wstring Key;
typedef std::vector<Math::Vector4f> Value;
struct Compare : stdext::hash_compare<Key, std::less<Key> > { Compare& operator=(const Compare&) { return *this; } };
typedef stdext::_Hmap_traits<Key, Value, Compare, std::allocator<std::pair<const Key, Value> >, false> Traits;
// FUNCTION: 0x0068A1F0 stdext::_Hash::_Copy
template class stdext::_Hash<Traits>;



