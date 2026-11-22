#include <string>
// FUNCTION: 0x008719E0 std::basic_string<char>::_Construct
void make_string(std::string* p, std::wstring::const_iterator first, std::wstring::const_iterator last) {
    new (p) std::string(first, last);
}
