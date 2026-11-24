#include "FacialAnimation/FacialAnimationBlueprint.h"

namespace FacialAnimation {
typedef stdext::hash_map<ECBase::ECString, FacialAnimationBlueprint*> BlueprintMap;

class FacialAnimationManager {
public:
    static void __fastcall DeleteAllBlueprints(BlueprintMap& blueprints);
};
}

// Shutdown passes the blueprint map at manager + 0x60 in ECX.
// FUNCTION: 0x0084DD20
void __fastcall FacialAnimation::FacialAnimationManager::DeleteAllBlueprints(BlueprintMap& blueprints) {
    BlueprintMap::iterator it;
    for (it = blueprints.begin(); it != blueprints.end(); ++it) {
        delete (*it).second;
    }
    blueprints.clear();
}

