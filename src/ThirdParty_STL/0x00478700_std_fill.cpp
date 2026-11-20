#include <algorithm>
namespace std { class wstring { int pad[7]; public: wstring& operator=(const wstring&); }; }
struct OnlineRec24 { int id; int status; std::wstring text; };
// FUNCTION: 0x00478700 std::_Fill<OnlineRec24*,OnlineRec24>
template void std::_Fill(OnlineRec24*, OnlineRec24*, const OnlineRec24&);
