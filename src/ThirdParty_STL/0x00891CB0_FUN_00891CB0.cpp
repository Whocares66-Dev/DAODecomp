#include <hash_map>
#include <list>
struct Elem16 { Elem16(const Elem16& src); std::list<int> list0; int d; };
namespace Input { struct BindingList : Elem16 { BindingList(); BindingList(const BindingList& src) : Elem16(src) {} bool operator==(const BindingList&) const { return true; } bool operator<(const BindingList&) const { return false; } }; }
struct Compare : stdext::hash_compare<int> { size_t operator()(int x) const { return x; } bool operator()(int a, int b) const { return a < b; } };
typedef stdext::_Hmap_traits<int,Input::BindingList,Compare,std::allocator<std::pair<const int,Input::BindingList> >,false> Traits;
// FUNCTION: 0x00891CB0 stdext::_Hash::insert
template class stdext::_Hash<Traits>;
