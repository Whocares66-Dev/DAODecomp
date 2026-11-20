#include <list>
#include <utility>
struct Elem16 { Elem16(const Elem16& src); std::list<int> list0; int d; };
namespace Input { struct BindingList : Elem16 { BindingList(); BindingList(const BindingList& src) : Elem16(src) {} bool operator==(const BindingList&) const { return true; } bool operator<(const BindingList&) const { return false; } }; }
// FUNCTION: 0x00891AA0 std::list<std::pair<int const ,Input::BindingList>,std::allocator<std::pair<int const ,Input::BindingList> > >::_Buynode
template class std::list<std::pair<const int, Input::BindingList> >;


