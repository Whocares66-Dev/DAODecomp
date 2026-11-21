#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
#include <vector>
namespace AddInsManager { struct AddInEntry { std::wstring name; int rest[4]; }; }
// FUNCTION: 0x005F2510 std::vector<AddInsManager::AddInEntry>::resize
template class std::vector<AddInsManager::AddInEntry>;
