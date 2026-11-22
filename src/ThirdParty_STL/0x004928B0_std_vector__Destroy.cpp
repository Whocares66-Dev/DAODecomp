// Keep VC8's unused wide-string typedef distinct from the verified class.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "LockerDownloadRequest.h"
struct OnlineRec48 { LockerDownloadRequest request; ~OnlineRec48() {} };
// FUNCTION: 0x004928B0 std::vector<OnlineRec48>::_Destroy
template class std::vector<OnlineRec48>;
