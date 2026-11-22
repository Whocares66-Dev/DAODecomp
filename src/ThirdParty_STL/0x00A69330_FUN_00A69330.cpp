#include <map>
namespace std { template<> struct pair<const wchar_t*, const wchar_t*> { const wchar_t* first; const wchar_t* second; bool operator<(const pair&) const; }; }
// Inserts a pair of wide-string pointers into a tree when absent.
// FUNCTION: 0x00A69330 std::_Tree::insert
template class std::map<std::pair<const wchar_t*,const wchar_t*>, int>;
