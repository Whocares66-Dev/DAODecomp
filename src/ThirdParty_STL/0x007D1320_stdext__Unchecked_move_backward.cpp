#include <vector>

namespace EC { namespace Cutscene { namespace Actor {
struct BlendGadRecord {
    int unk0, unk4, unk8, unkC, unk10, unk14, unk18, unk1C, unk20;
    BlendGadRecord& operator=(const BlendGadRecord&);
};
} } }

// FUNCTION: 0x007D1320 stdext::_Unchecked_move_backward<EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord*>
template EC::Cutscene::Actor::BlendGadRecord* stdext::_Unchecked_move_backward(EC::Cutscene::Actor::BlendGadRecord*, EC::Cutscene::Actor::BlendGadRecord*, EC::Cutscene::Actor::BlendGadRecord*);
