#include <string>
namespace std {
template<> basic_string<wchar_t>::basic_string(const basic_string<wchar_t>&);
template<> class _Move_operation_category<wstring> { public: typedef _Undefined_move_tag _Move_cat; };
}
#include <vector>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
// FUNCTION: 0x0069C3E0 std::vector<std::basic_string<wchar_t>>::_Insert_n
template class std::vector<std::wstring>;

