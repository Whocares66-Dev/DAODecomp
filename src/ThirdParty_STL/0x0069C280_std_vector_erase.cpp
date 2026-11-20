#include <vector>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
typedef std::vector<std::wstring> WVector;
// FUNCTION: 0x0069C280 std::vector::erase
template WVector::iterator WVector::erase(WVector::iterator, WVector::iterator);
