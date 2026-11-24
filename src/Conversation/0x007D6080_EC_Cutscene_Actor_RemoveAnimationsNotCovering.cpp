#include "EC/Cutscene/Actor/ClipRecord.h"  // verified class header (tools/adopt.py)
namespace EC {
namespace Cutscene {
namespace Actor {
    // ClipRecord::s_empty is defined by the engine.
    extern ClipRecord DAT_00C38E90;

    class ActionPlayAnimation {
    public:
        void UndoAppliedGad();
    };
}
}
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& At(unsigned int i) { if (i < size()) return ((T* volatile&)first)[i]; return EC::Cutscene::Actor::DAT_00C38E90; }
    void RemoveAt(unsigned int index);
};
}

// The verified header uses the Actor namespace for the nested record types.
class Actor {
public:
    typedef EC::Cutscene::Actor::ClipRecord ClipRecord;
    typedef EC::Cutscene::Actor::ActionPlayAnimation ActionPlayAnimation;
    void RemoveAnimation(ECBase::ECString* treeName, ECBase::ECString* clipName);
    void RemoveAnimationsNotCovering(volatile float time);

    char pad0[0x528];
    ECBase::ECDynArray<ClipRecord> clipRecords;
};

// FUNCTION: 0x007D6080
void Actor::RemoveAnimationsNotCovering(volatile float time)
{
    unsigned int i = 0;
    while (i < clipRecords.size()) {
        ClipRecord* r = &clipRecords.At(i);
        double start = r->f38;
        double t = time;
        if (!(t < start || t >= r->f3c)) {
            ++i;
        } else {
            RemoveAnimation(&r->name, &r->desc);
            reinterpret_cast<ActionPlayAnimation*>(r->i40)->UndoAppliedGad();
            clipRecords.RemoveAt(i);
        }
    }
}
