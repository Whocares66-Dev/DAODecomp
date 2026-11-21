#include <vector>
#include <string>
template<> std::wstring::~basic_string();
struct PRCItem { std::wstring text; int value; };
// FUNCTION: 0x00483F40 std::vector<PRCItem>::resize
template class std::vector<PRCItem>;
