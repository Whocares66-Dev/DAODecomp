#include <map>
#include <string>
class GFxMovieView;
template<class T> class GPtr {
public:
    T* p;
    GPtr();
    GPtr(const GPtr&);
    ~GPtr();
    GPtr& operator=(const GPtr&);
    bool operator==(const GPtr&) const;
    bool operator<(const GPtr&) const;
};
// FUNCTION: 0x005114F0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,GPtr<GFxMovieView>>>::_Buynode
template class std::_Tree<std::_Tmap_traits<std::wstring,GPtr<GFxMovieView>,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,GPtr<GFxMovieView> > >,false> >;
