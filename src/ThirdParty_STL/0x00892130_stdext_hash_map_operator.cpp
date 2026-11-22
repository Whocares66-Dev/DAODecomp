#include <hash_map>
#include <list>
namespace std { template<> list<int>::list(size_type); template<> list<int>::~list() throw(); }
struct Elem16 { Elem16() : list0(0) {} Elem16(const Elem16& src); std::list<int> list0; int d; };
namespace Core { template<class T> struct ListQueue : Elem16 { ListQueue(int = 0); ListQueue(const ListQueue& src) : Elem16(src) {} bool operator==(const ListQueue&) const { return true; } bool operator<(const ListQueue&) const { return false; } }; } namespace Input { typedef Core::ListQueue<int> BindingList; }
// FUNCTION: 0x00892130 stdext::hash_map<int,Core::ListQueue<int> >::operator[]
template class stdext::hash_map<int, Input::BindingList>;


