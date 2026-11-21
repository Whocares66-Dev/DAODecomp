#include <algorithm>
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)



namespace GUI { namespace HeadPreset {
struct ModelWeight {
    ResourceHandle handle;
    float weight;
};
} }

// FUNCTION: 0x007BC9C0 std::fill<GUI::HeadPreset::ModelWeight*,GUI::HeadPreset::ModelWeight>
template void std::fill<GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight>(GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*, const GUI::HeadPreset::ModelWeight&);
