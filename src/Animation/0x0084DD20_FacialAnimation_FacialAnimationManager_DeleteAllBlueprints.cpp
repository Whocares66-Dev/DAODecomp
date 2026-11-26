#include "FacialAnimation/FacialAnimationBlueprint.h"
#include "ECBase/ECStringHashParams.h"

namespace FacialAnimation {
typedef stdext::hash_map<ECBase::ECString, FacialAnimationBlueprint*, ECBase::ECHashParams<ECBase::ECString> > BlueprintMap;

class FacialAnimationManager {
public:
    static void __fastcall DeleteAllBlueprints(BlueprintMap& blueprints);
};
}

template<> void std::list<FacialAnimation::BlueprintMap::value_type>::clear();
template<> void std::vector<FacialAnimation::BlueprintMap::_Myvec_value_type>::_Assign_n(
    size_type, const FacialAnimation::BlueprintMap::_Myvec_value_type&);

// Shutdown passes the blueprint map at manager + 0x60 in ECX.
// FUNCTION: 0x0084DD20
void __fastcall FacialAnimation::FacialAnimationManager::DeleteAllBlueprints(BlueprintMap& blueprints) {
    BlueprintMap::iterator it;
    for (it = blueprints.begin(); it != blueprints.end(); ++it) {
        delete (*it).second;
    }
    blueprints.clear();
}
