#include <memory>
#include "Rec4C.h"  // verified class header (tools/adopt.py)

namespace GUI { class HeadPreset { public: struct MaterialVector : ::Rec4C { }; }; }

// FUNCTION: 0x007B4790 std::_Uninit_fill_n<GUI::HeadPreset::MaterialVector *,unsigned int,GUI::HeadPreset::MaterialVector>
template void std::_Uninit_fill_n(GUI::HeadPreset::MaterialVector*, unsigned int, const GUI::HeadPreset::MaterialVector&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

