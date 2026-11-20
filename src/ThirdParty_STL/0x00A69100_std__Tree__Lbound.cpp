#include <map>
#include <utility>
namespace std {
template<> struct pair<const wchar_t*, const wchar_t*> {
    const wchar_t* first;
    const wchar_t* second;
    bool operator<(const pair& other) const;
};
}
typedef std::pair<const wchar_t*, const wchar_t*> WP;
// FUNCTION: 0x00A69100 std::_Tree<std::pair<wchar_t const *,wchar_t const *>>::_Lbound
template class std::map<WP, int>;
