#include <map>
#include <string>
class GFxMovieView;
template<class T> class GPtr { public: T* p; ~GPtr(); };
// FUNCTION: 0x00513A20 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,GPtr<GFxMovieView>>>::erase
template class std::_Tree<std::_Tmap_traits<std::wstring,GPtr<GFxMovieView>,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,GPtr<GFxMovieView> > >,false> >;
