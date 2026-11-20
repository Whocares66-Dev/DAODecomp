#include <algorithm>
namespace std { struct wstring { int d[7]; wstring& operator=(const wstring&); }; }
struct OnlineRec48 { int unk00; std::wstring unk04; std::wstring unk20; int unk3C; int unk40; unsigned char unk44; };
// FUNCTION: 0x00491C60 std::_Copy_opt<OnlineRec48*,OnlineRec48*>
template OnlineRec48* std::_Copy_opt(OnlineRec48*, OnlineRec48*, OnlineRec48*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
