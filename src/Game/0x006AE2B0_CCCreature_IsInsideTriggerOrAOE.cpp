// Candidate for 0x006AE2B0 CCCreature::IsInsideTriggerOrAOE. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Core {
    class TriggerSet {
    public:
        template<class T> bool VectorContains(T* value);
    };
}

class CCCreature {
public:
    int pad0[0xBA8 / 4];        // 0x000 - 0xBA7
    Core::TriggerSet triggerSet; // 0xBA8
    bool IsInsideTriggerOrAOE(unsigned int id);
};

// FUNCTION: 0x006AE2B0
bool CCCreature::IsInsideTriggerOrAOE(unsigned int id)
{
    return triggerSet.VectorContains(&id);
}
