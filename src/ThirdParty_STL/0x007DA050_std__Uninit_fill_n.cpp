#include <vector>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

template<class T> class ECDynArray {
public:
    ~ECDynArray();
    int unk0[4];
};
}
namespace CutscenePlayer {
class BindRecord {
public:
    BindRecord(const BindRecord& other);
    char pad0[0x3c];
    ECBase::ECDynArray<ECBase::ECString> animationTreeNames;
};
}
// FUNCTION: 0x007DA050 std::_Uninit_fill_n<CutscenePlayer::BindRecord*>
void* g_0_0 = (void*)(void(*)(CutscenePlayer::BindRecord*,unsigned int,const CutscenePlayer::BindRecord&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CutscenePlayer::BindRecord*,unsigned int,CutscenePlayer::BindRecord>;
