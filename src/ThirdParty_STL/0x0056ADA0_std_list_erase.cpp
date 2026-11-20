#define protected public
#include <list>
#include <string>
#include <vector>
#include <utility>
#undef protected
namespace Math { struct Vector4f { float x,y,z,w; bool operator==(const Vector4f&) const; bool operator<(const Vector4f&) const; }; }
typedef std::pair<std::wstring, std::vector<Math::Vector4f> > Value;
typedef std::_List_nod<Value,std::allocator<Value> >::_Node Node;
template __declspec(noinline) void std::vector<Math::Vector4f>::_Tidy();
template __declspec(noinline) std::basic_string<wchar_t>::~basic_string();
template __forceinline void std::allocator<Node>::destroy(Node*);
// FUNCTION: 0x0056ADA0 std::list::erase
template class std::list<Value>;

