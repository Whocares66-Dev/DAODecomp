#include "FacialAnimation/FacialAnimationBlueprint.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECString.h"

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

// From src/Animation/0x0084D120_FacialAnimation_FacialAnimationManager_EraseBlueprint.cpp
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
