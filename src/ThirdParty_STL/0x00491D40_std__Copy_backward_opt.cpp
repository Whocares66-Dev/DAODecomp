#include <xutility>
#include <StdWString.h>
struct OnlineRec48 {
    int unk00;
    std::wstring unk04;
    std::wstring unk20;
    int unk3C;
    int unk40;
    unsigned char unk44;
};
// FUNCTION: 0x00491D40 std::_Copy_backward_opt<OnlineRec48*,OnlineRec48*>
template OnlineRec48* __cdecl std::_Copy_backward_opt(OnlineRec48*, OnlineRec48*, OnlineRec48*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
