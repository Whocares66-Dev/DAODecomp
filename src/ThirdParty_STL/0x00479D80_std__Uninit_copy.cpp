#include <memory>
namespace OnlineFeatures {
struct Achievement {
    char data[0x124];
    Achievement(const Achievement&);
    ~Achievement();
};
}
// FUNCTION: 0x00479D80 std::_Uninit_copy<OnlineFeatures::Achievement*>
template OnlineFeatures::Achievement* std::_Uninit_copy(OnlineFeatures::Achievement*, OnlineFeatures::Achievement*, OnlineFeatures::Achievement*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
