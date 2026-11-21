#include <list>
#include <string>
#include <utility>
struct Value20 { int data[5]; bool operator<(const Value20& other) const { return data[0] < other.data[0]; } bool operator==(const Value20& other) const { return data[0] == other.data[0]; } };
// FUNCTION: 0x004C5530 std::list<std::pair<std::basic_string<wchar_t>,Value20>>::_Buynode
template class std::list<std::pair<std::wstring, Value20> >;
