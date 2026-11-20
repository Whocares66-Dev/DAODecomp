// Candidate for 0x007BBF00 std::_Copy_opt<GUI::HeadPreset::ModelWeight*,GUI::HeadPreset::ModelWeight*>.
// A standard-library function: the element is a ModelWeight (12 bytes): a ResourceHandle at +0
// (copied by its operator=) and a float at +8 (copied by value).
#include <algorithm>
#include <iterator>

class ResourceHandle {
public:
    ResourceHandle& operator=(const ResourceHandle& other);
    void* target;
    unsigned char weak;
};

namespace GUI {
namespace HeadPreset {
struct ModelWeight {
    ResourceHandle handle;
    float unk8;
};
}
}

// FUNCTION: 0x007BBF00 std::_Copy_opt<GUI::HeadPreset::ModelWeight*,GUI::HeadPreset::ModelWeight*>
template GUI::HeadPreset::ModelWeight* std::_Copy_opt(GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
