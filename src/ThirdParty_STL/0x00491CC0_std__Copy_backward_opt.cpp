#include <algorithm>
#include <string>
namespace std { template<> wstring& wstring::operator=(const wstring&); }
struct OnlineRec68 {
    int unk00, unk04;
    std::wstring unk08, unk24, unk40;
    int unk5c, unk60;
    char unk64, unk65, unk66;
};
// FUNCTION: 0x00491CC0 std::_Copy_backward_opt<OnlineRec68*,OnlineRec68*>
template OnlineRec68* __cdecl std::_Copy_backward_opt(OnlineRec68*, OnlineRec68*, OnlineRec68*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

