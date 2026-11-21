#include <algorithm>
#include <iterator>
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)



namespace GUI { namespace HeadPreset {
struct ModelWeight {
    ResourceHandle handle;
    float unk8;
};
} }

// FUNCTION: 0x007BBF40 std::_Copy_backward_opt<GUI::HeadPreset::ModelWeight*,GUI::HeadPreset::ModelWeight*>
template GUI::HeadPreset::ModelWeight* __cdecl std::_Copy_backward_opt(
    GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*,
    std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
