#include <algorithm>
namespace std { class wstring { int pad[7]; public: wstring& operator=(const wstring&); }; }
struct OnlineRec48 { int unk00; std::wstring unk04; std::wstring unk20; int unk3C; int unk40; unsigned char unk44; };
// FUNCTION: 0x00491E30 std::_Fill<OnlineRec48*,OnlineRec48>
template void std::_Fill(OnlineRec48*, OnlineRec48*, const OnlineRec48&);
