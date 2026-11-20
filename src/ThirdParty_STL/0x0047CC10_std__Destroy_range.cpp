#include <memory>
#include <StdWString.h>
struct OnlineRec40A { int unk0[2]; std::wstring unk8; std::wstring unk24; };
// FUNCTION: 0x0047CC10 std::_Destroy_range<OnlineRec40A,std::allocator<OnlineRec40A> >
template void std::_Destroy_range(OnlineRec40A*, OnlineRec40A*, std::allocator<OnlineRec40A>&, std::_Nonscalar_ptr_iterator_tag);
