// Candidate for 0x0084D120 FacialAnimation::FacialAnimationManager::EraseBlueprint.

#include "FacialAnimation/FacialAnimationBlueprint.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECStringHashParams.h"

namespace FacialAnimation {
typedef stdext::hash_map<ECBase::ECString, FacialAnimationBlueprint*, ECBase::ECHashParams<ECBase::ECString> > BlueprintMap;

class FacialAnimationManager {
public:
    void EraseBlueprint(const ECBase::ECString& name);
    BlueprintMap blueprints;
};
}

template<> FacialAnimation::BlueprintMap::iterator
FacialAnimation::BlueprintMap::_Mybase::lower_bound(const ECBase::ECString&);
template<> FacialAnimation::BlueprintMap::iterator
FacialAnimation::BlueprintMap::_Mybase::erase(FacialAnimation::BlueprintMap::iterator);

// FUNCTION: 0x0084D120
void FacialAnimation::FacialAnimationManager::EraseBlueprint(const ECBase::ECString& name)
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
