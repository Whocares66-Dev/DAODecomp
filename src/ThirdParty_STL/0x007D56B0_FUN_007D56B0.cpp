#include <string>
#include <xmemory>
namespace EC { namespace Cutscene { namespace Actor {
struct ClipRecord { std::wstring text; int data[10]; ClipRecord(); ClipRecord(const ClipRecord&); ~ClipRecord(); };
}}}
namespace std { template<> void _Destroy_range(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, allocator<EC::Cutscene::Actor::ClipRecord>&, _Nonscalar_ptr_iterator_tag); }
#include <vector>
// Reserves storage for cutscene clip records.
// FUNCTION: 0x007D56B0 std::vector<EC::Cutscene::Actor::ClipRecord>::reserve
template class std::vector<EC::Cutscene::Actor::ClipRecord>;
