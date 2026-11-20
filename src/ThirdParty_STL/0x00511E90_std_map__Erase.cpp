#include <map>
#include <string>
class GFxMovieView;
template<> __declspec(noinline) std::basic_string<wchar_t>::~basic_string();
typedef std::wstring ECString;
template<class T> class GPtr { public: T* p; __forceinline ~GPtr() { if (p) { ((void (__fastcall *)(T*, int))(*(void***)((char*)p + 8))[1])(p, 0); } } };
typedef std::_Tmap_traits<ECString,GPtr<GFxMovieView>,std::less<ECString>,std::allocator<std::pair<const ECString,GPtr<GFxMovieView> > >,false> Traits;
struct NodeAccess : std::_Tree_nod<Traits> { typedef _Node Node; };
template __forceinline NodeAccess::Node::~_Node();
// FUNCTION: 0x00511E90 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,GPtr<GFxMovieView>>>::_Erase
template class std::_Tree<Traits>;

