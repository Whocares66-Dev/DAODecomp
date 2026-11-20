#include <vector>

namespace EC {
namespace Cutscene {
class Actor {
public:
    class ActionPlayAnimation {
    public:
        void ResetAppliedGad();
    };

    class ClipRecord {
    public:
        char pad0[0x40];
        ActionPlayAnimation* action;
    };

    void ResetClipGads();

    char pad0[0x528];
    std::vector<ClipRecord> clipRecords;
};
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
void EC::Cutscene::Actor::ResetClipGads()
{
    for (Rec* it = VBegin(clipRecords); it != VEnd(clipRecords); ++it) {
        it->action->ResetAppliedGad();
    }
}
