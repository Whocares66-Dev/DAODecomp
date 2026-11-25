#include <vector>
#include "EC/Cutscene/Actor/ClipRecord.h"  // verified class header (tools/adopt.py)
#include <xutility>



namespace EC {
namespace Cutscene {
namespace Actor {
class ActionPlayAnimation {
public:
    void ResetAppliedGad();
};

class Actor {
public:
    void ResetClipGads();

    char pad0[0x528];
    std::vector<ClipRecord> clipRecords;
};
}
}
}

typedef EC::Cutscene::Actor::ClipRecord Rec;
typedef std::vector<Rec> Vec;

static __forceinline Rec* VBegin(Vec& v)
{
    return !v.empty() ? &*v.begin() : 0;
}

static __forceinline Rec* VEnd(Vec& v)
{
    return !v.empty() ? &*(v.end() - 1) + 1 : 0;
}

// FUNCTION: 0x007D3BC0
void EC::Cutscene::Actor::Actor::ResetClipGads()
{
    for (Rec* it = VBegin(clipRecords); it != VEnd(clipRecords); ++it) {
        ((ActionPlayAnimation*)it->i40)->ResetAppliedGad();
    }
}
