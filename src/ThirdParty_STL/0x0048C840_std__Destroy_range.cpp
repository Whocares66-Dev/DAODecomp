#include "Online/DatedRecord.h"  // verified class header (tools/adopt.py)
namespace Online {

}
namespace std {
template<class Iterator> void __stdcall _Destroy_range(Iterator first, Iterator last) {
    for (; first != last; ++first)
        first->~DatedRecord();
}
}
// FUNCTION: 0x0048C840 std::_Destroy_range<Online::DatedRecord*>
template void __stdcall std::_Destroy_range<Online::DatedRecord*>(Online::DatedRecord*, Online::DatedRecord*);
