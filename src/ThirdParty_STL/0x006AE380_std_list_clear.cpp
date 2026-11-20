#include <list>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
class Resources { public: void Release(); ~Resources() { Release(); } };
struct NamedEntry { std::wstring name; Resources resource; bool operator==(const NamedEntry&) const; bool operator<(const NamedEntry&) const; };
// FUNCTION: 0x006AE380 std::list<NamedEntry>::clear
template class std::list<NamedEntry>;
