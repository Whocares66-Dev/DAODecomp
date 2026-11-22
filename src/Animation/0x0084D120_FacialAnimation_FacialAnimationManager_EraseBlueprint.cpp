// Candidate for 0x0084D120 FacialAnimation::FacialAnimationManager::EraseBlueprint.

#include "FacialAnimation/FacialAnimationBlueprint.h"  // verified class header (tools/adopt.py)
namespace FacialAnimation {
typedef stdext::hash_map<std::wstring, FacialAnimationBlueprint*> BlueprintMap;

class FacialAnimationManager {
public:
    void EraseBlueprint(const std::wstring& name);
    BlueprintMap blueprints;
};
}

// FUNCTION: 0x0084D120
void FacialAnimation::FacialAnimationManager::EraseBlueprint(const std::wstring& name)
{
    if (!blueprints.empty()) {
        BlueprintMap::iterator it;
        it = blueprints.find(name);
        if (it != blueprints.end()) {
            FacialAnimationBlueprint* bp = it->second;
            blueprints.erase(it);
            delete bp;
        }
    }
}
