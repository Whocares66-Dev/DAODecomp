#pragma strict_gs_check(on)
// Keep VC8's unused wide-string typedef distinct from the verified declaration.
#define wstring VC8_wstring
#include <vector>
#include <string>
#include <utility>
#undef wstring



#include "EC/Cutscene/Actor/ClipRecord.h"




namespace std { template<> void _Destroy_range(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, allocator<EC::Cutscene::Actor::ClipRecord>&, _Nonscalar_ptr_iterator_tag); }
namespace std { template<> void _Fill(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, const EC::Cutscene::Actor::ClipRecord&); }
// Inserts copies of a clip record into a vector.
// FUNCTION: 0x007D4C40 std::vector<EC::Cutscene::Actor::ClipRecord>::_Insert_n
template void std::vector<EC::Cutscene::Actor::ClipRecord>::_Insert_n(iterator, size_type, const EC::Cutscene::Actor::ClipRecord&);







