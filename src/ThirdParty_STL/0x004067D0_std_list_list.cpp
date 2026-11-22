#include <list>
#include <string>
#include <utility>

typedef std::pair<std::wstring, int> ListValue;
// FUNCTION: 0x004067D0 std::list<std::pair<std::basic_string<wchar_t>,int>>::list
template class std::list<ListValue>;
void ConstructList(std::list<ListValue>* p) { new (p) std::list<ListValue>(); }
