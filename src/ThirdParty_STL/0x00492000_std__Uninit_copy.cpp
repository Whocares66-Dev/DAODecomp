#include <memory>
#include "LockerUploadRequest.h"  // verified class header (tools/adopt.py)
struct OnlineRec68 {
    LockerUploadRequest request;
    bool operator==(const OnlineRec68& o) const { return this == &o; }
    bool operator<(const OnlineRec68& o) const { return this < &o; }
};
// FUNCTION: 0x00492000 std::_Uninit_copy<OnlineRec68*,OnlineRec68*>
template OnlineRec68* std::_Uninit_copy(OnlineRec68*, OnlineRec68*, OnlineRec68*, std::allocator<OnlineRec68>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

