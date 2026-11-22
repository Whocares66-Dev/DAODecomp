// Keep the header's layout-only string declaration distinct from the STL typedef.
#define wstring ClipRecord_wstring
#include "EC/Cutscene/Actor/ClipRecord.h"
#undef wstring
#include <xmemory>
namespace std { template<> void _Destroy_range(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, allocator<EC::Cutscene::Actor::ClipRecord>&, _Nonscalar_ptr_iterator_tag); }
#include <vector>
// Reserves storage for cutscene clip records.
// FUNCTION: 0x007D56B0 std::vector<EC::Cutscene::Actor::ClipRecord>::reserve
template void std::vector<EC::Cutscene::Actor::ClipRecord>::reserve(size_type);
