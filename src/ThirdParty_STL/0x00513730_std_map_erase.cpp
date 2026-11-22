#include <map>
#include <string>
#include "GFxResource.h"
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
class GFxMovieDef : public GFxResource {};
template<class T> class GPtr {
public:
 T* p;
 GPtr() : p(0) {}
 GPtr(const GPtr& x) : p(x.p) {}
 ~GPtr() throw() { if (p) p->Release(); }
};
// FUNCTION: 0x00513730 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,GPtr<GFxMovieDef>>>::erase
template class std::map<std::wstring, GPtr<GFxMovieDef> >;
template class std::_Tree<std::_Tmap_traits<std::wstring, GPtr<GFxMovieDef>, std::less<std::wstring>, std::allocator<std::pair<const std::wstring, GPtr<GFxMovieDef> > >, false> >;


