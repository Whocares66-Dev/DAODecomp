#include <memory>
namespace std { class wstring { public: wstring(); wstring(const wstring&); ~wstring(); int unk[6]; }; }
namespace Online { class EntitlementInfo { public: EntitlementInfo(const EntitlementInfo&); std::wstring first; int unk18, unk1C, unk20; std::wstring second; int unk3C; }; }
template Online::EntitlementInfo* std::_Uninit_copy(Online::EntitlementInfo*, Online::EntitlementInfo*, Online::EntitlementInfo*, std::allocator<Online::EntitlementInfo>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
// FUNCTION: 0x0047A110 std::_Uninit_copy<Online::EntitlementInfo*,Online::EntitlementInfo*,std::allocator<Online::EntitlementInfo> >
