// Candidate for 0x005D1D40 std::vector<Math::CollisionOutputParameter>::resize. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.
#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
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
// FUNCTION: 0x005D1D40 std::vector<Math::CollisionOutputParameter>::resize
template class std::vector<Math::CollisionOutputParameter>;
