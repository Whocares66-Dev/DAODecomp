#include <xutility>
#include <StdWString.h>
struct OnlineRec40A {
    unsigned char unk0;
    int unk4;
    std::wstring unk8;
    std::wstring unk24;
};
// FUNCTION: 0x004756E0 std::_Copy_backward_opt<OnlineRec40A*,OnlineRec40A*>
template OnlineRec40A* __cdecl std::_Copy_backward_opt(OnlineRec40A*, OnlineRec40A*, OnlineRec40A*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
