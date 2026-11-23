#pragma once

// Add this action's declarations to the shared Actor definition.
#define ActionSpeakLine ActionSpeakLine; class ActionLightIntensity; void SetLightIntensity(float intensity)
// Retain the constructor declaration used by this action's matched source.
#define LoadCurves(gffStruct) LoadCurves(gffStruct); Action(void* reader, void* actor)
#include "EC/Cutscene/Actor/Action.h"
#undef LoadCurves
#undef ActionSpeakLine

namespace EC {
namespace Cutscene {
class Actor::ActionLightIntensity : public Actor::Action {
public:
    ActionLightIntensity(void* gffStruct, void* actor);
    virtual ~ActionLightIntensity() {}
    virtual void Update(float dt, float tLocal);
};
}
}
