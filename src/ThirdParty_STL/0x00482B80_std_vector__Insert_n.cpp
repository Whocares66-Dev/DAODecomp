#include <vector>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
namespace Online { class EntitlementInfo { public: EntitlementInfo(); EntitlementInfo(const EntitlementInfo&); ~EntitlementInfo() {} std::wstring first; int a; std::wstring second; int b; }; }
struct PrereqItem : Online::EntitlementInfo {};
// FUNCTION: 0x00482B80 std::vector<PrereqItem>::_Insert_n
template class std::vector<PrereqItem>;

