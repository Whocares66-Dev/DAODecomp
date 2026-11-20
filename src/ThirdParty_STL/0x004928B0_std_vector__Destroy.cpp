#include <vector>
class LockerDownloadRequest { public: ~LockerDownloadRequest(); int pad0; std::wstring first; int pad1[3]; std::wstring second; };
struct OnlineRec48 { LockerDownloadRequest request; ~OnlineRec48() {} };
// FUNCTION: 0x004928B0 std::vector<OnlineRec48>::_Destroy
template class std::vector<OnlineRec48>;
