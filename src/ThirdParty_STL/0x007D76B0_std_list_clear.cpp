#include <list>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
namespace Multithreading {
template<class T> struct SynchSafePointer { T* p; void Release(); ~SynchSafePointer() { Release(); } };
}
struct Elem { bool operator<(const Elem&) const; bool operator==(const Elem&) const;  std::wstring name; Multithreading::SynchSafePointer<int> ptr; };
// FUNCTION: 0x007D76B0 std::list<Elem>::clear
template class std::list<Elem>;
