#include <map>
#include <string>
#include "GFxResource.h"  // verified class header (tools/adopt.py)

class GFxMovieDef : public GFxResource {};
template<> __declspec(noinline) std::basic_string<wchar_t>::~basic_string();
typedef std::wstring ECString;
template<class T> class GPtr { public: T* p; __forceinline ~GPtr() throw() { if (p) p->Release(); } };
typedef std::_Tmap_traits<ECString,GPtr<GFxMovieDef>,std::less<ECString>,std::allocator<std::pair<const ECString,GPtr<GFxMovieDef> > >,false> Traits;
struct NodeAccess : std::_Tree_nod<Traits> { typedef _Node Node; };
template __forceinline NodeAccess::Node::~_Node();
// FUNCTION: 0x00511E00 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,GPtr<GFxMovieDef>>>::_Erase
template class std::_Tree<std::_Tmap_traits<ECString,GPtr<GFxMovieDef>,std::less<ECString>,std::allocator<std::pair<const ECString,GPtr<GFxMovieDef> > >,false> >;




