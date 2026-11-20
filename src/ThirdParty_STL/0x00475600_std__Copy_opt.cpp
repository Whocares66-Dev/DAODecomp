#include <xutility>
#include <StdWString.h>

struct OnlineRec40A {
    unsigned char unk0;
    int unk4;
    std::wstring unk8;
    std::wstring unk24;
};

// FUNCTION: 0x00475600 std::_Copy_opt<OnlineRec40A*,OnlineRec40A*>
template OnlineRec40A* std::_Copy_opt(OnlineRec40A*, OnlineRec40A*, OnlineRec40A*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
