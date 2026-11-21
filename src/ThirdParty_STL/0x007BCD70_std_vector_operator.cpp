#include <vector>
#include <string>
#include <utility>
typedef std::pair<std::wstring, int> Elem;
template<> void std::vector<Elem>::_Destroy(pointer, pointer);
// FUNCTION: 0x007BCD70 std::vector<std::pair<std::basic_string<wchar_t>,int>>::operator=
template class std::vector<Elem>;
