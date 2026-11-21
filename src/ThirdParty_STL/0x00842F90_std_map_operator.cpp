#include <map>
#include <string>
namespace std {
template<> __declspec(noinline) basic_string<wchar_t>::basic_string();
template<> __declspec(noinline) basic_string<wchar_t>::basic_string(const basic_string<wchar_t>&);
template<> __declspec(noinline) basic_string<wchar_t>::~basic_string();
}
// FUNCTION: 0x00842F90 std::map<unsigned short,std::basic_string<wchar_t>>::operator[]
template class std::map<unsigned short, std::wstring>;
