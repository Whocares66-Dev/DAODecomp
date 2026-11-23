// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x006496C0 std::vector<Math::CollisionOutputParameter>::_Tidy cannot be right because the real VC8 vector::_Tidy takes no arguments, whereas this function takes a bool and performs erase, swap, and resize. Candidate matches all 216 instruction bytes; only generated EH handler and funcinfo names differ. Real vector template instantiation produced 73 bytes; wrapper-shaped code produces exact bytes.
#include <vector>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
inline Math::CollisionOutputParameter::~CollisionOutputParameter() {}
inline Math::CollisionOutputParameter::CollisionOutputParameter(void* src = 0)
{
    if (src) {
        Math::CollisionOutputParameter* s = (Math::CollisionOutputParameter*)src;
        unk4 = s->unk4;
        f8 = s->f8; fC = s->fC; f10 = s->f10;
        f14 = s->f14; f18 = s->f18; f1C = s->f1C;
        i20 = s->i20; i24 = s->i24; i28 = s->i28; i2C = s->i2C;
        f30 = s->f30; i34 = s->i34; i38 = s->i38; i3C = s->i3C;
    } else {
        float z = 0.0f;
        unk3C = 0;
        unk8 = z; unkC = z; unk10 = z;
        unk14 = z; unk18 = z; unk1C = 1.0f;
        unk20 = 0; unk24 = 0;
        unk30 = z;
        unk28 = -1; unk2C = 0; unk4 = 0;
        unk34 = -1; unk38 = -1;
    }
}
// FUNCTION: 0x006496C0
void __fastcall FUN_006496C0(std::vector<Math::CollisionOutputParameter>* items, void*, bool releaseMemory)
{
    if (releaseMemory) {
        items->erase(items->begin(), items->end());
        std::vector<Math::CollisionOutputParameter>().swap(*items);
    } else if (!items->empty()) {
        items->resize(0);
    }
}

