#include <vector>
#include <string>
#include <utility>
extern template __declspec(noinline) std::wstring::~basic_string();
extern template __declspec(noinline) std::pair<std::wstring, std::wstring>::~pair();
// FUNCTION: 0x005D8A20 std::vector::resize
template class std::vector<std::pair<std::wstring,std::wstring> >;
