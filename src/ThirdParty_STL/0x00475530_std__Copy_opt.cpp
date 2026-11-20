#include <algorithm>
namespace std { class wstring { int pad[7]; public: wstring& operator=(const wstring&); }; }
struct OnlineRec24 { int id; int status; std::wstring text; };
typedef OnlineRec24* (*CopyFn)(OnlineRec24*, OnlineRec24*, OnlineRec24*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
// FUNCTION: 0x00475530 std::_Copy_opt<OnlineRec24*,OnlineRec24*>
CopyFn g = &std::_Copy_opt<OnlineRec24*, OnlineRec24*>;
