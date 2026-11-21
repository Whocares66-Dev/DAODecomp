#include <vector>
#include <string>
#include <utility>
namespace EC { namespace Cutscene { namespace Actor {
struct ClipRecord {
    std::wstring name, desc;
    float f38, f3c;
    int i40;
    ClipRecord();
    ClipRecord(const ClipRecord&);
    ~ClipRecord();
};
}}}
namespace std { template<> void _Destroy_range(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, allocator<EC::Cutscene::Actor::ClipRecord>&, _Nonscalar_ptr_iterator_tag); }
// Inserts copies of a clip record into a vector.
// FUNCTION: 0x007D4C40 std::vector<EC::Cutscene::Actor::ClipRecord>::_Insert_n
template class std::vector<EC::Cutscene::Actor::ClipRecord>;


