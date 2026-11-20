#include <map>
#include <string>
class GFxMovieDef;
template<class T> class GPtr {
public:
    T* p;
    GPtr();
    GPtr(const GPtr&);
    ~GPtr();
    GPtr& operator=(const GPtr&);
    bool operator==(const GPtr& o) const { return p == o.p; }
    bool operator<(const GPtr& o) const { return p < o.p; }
};
// FUNCTION: 0x00511450 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,GPtr<GFxMovieDef>>>::_Buynode
template class std::_Tree<std::_Tmap_traits<std::wstring,GPtr<GFxMovieDef>,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,GPtr<GFxMovieDef> > >,false> >;
