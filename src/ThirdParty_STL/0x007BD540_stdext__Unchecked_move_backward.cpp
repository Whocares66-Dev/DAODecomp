#include <vector>
#include <algorithm>

class ResourceHandle {
public:
    ResourceHandle& operator=(const ResourceHandle& other);
    void* target;
    unsigned char weak;
};
namespace GUI { namespace HeadPreset {
struct ModelWeight {
    ResourceHandle handle;
    float unk8;
};
} }
// FUNCTION: 0x007BD540 stdext::_Unchecked_move_backward<GUI::HeadPreset::ModelWeight*,GUI::HeadPreset::ModelWeight*>
GUI::HeadPreset::ModelWeight* (*g_0_0)(GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*) = &stdext::_Unchecked_move_backward<GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*>;
