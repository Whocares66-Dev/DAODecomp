#include <vector>
namespace Online {
class EntitlementInfo {
public:
    EntitlementInfo(const EntitlementInfo&);
    ~EntitlementInfo();
    char data[0x40];
};
}
struct PrereqItem { Online::EntitlementInfo info; };
// FUNCTION: 0x0047CE40 std::_Uninit_fill_n<PrereqItem*>
void* force_it = (void*)(void(*)(PrereqItem*, unsigned int, const PrereqItem&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<PrereqItem*, unsigned int, PrereqItem>;
