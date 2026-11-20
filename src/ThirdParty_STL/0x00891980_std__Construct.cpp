#include <list>
#include <utility>
struct Elem16 { Elem16(const Elem16& src); std::list<int> list0; int d; };
namespace Input { struct BindingList : Elem16 { BindingList(const BindingList& src) : Elem16(src) {} }; }
template void std::_Construct<std::pair<const int, Input::BindingList>, std::pair<const int, Input::BindingList> >(std::pair<const int, Input::BindingList>*, const std::pair<const int, Input::BindingList>&);
// FUNCTION: 0x00891980 std::_Construct<std::pair<int const ,Input::BindingList>,std::pair<int const ,Input::BindingList>>
