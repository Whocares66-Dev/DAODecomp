#include "AnimWeightRequests.h"
#include "AnimBase.h"

// Layout of the request-bearing portion of an AnimBase instance.  The
// AnimBase declaration supplied by AnimWeightRequests.h only exposes calls.
class AnimBaseWeightRequestLayout {
public:
    char pad0[0x208];
    AnimWeightRequests weightRequests;
    void SetWeightRequest(int slot, int mode, float value, float blend);
};

class GdaTables {
public:
    static void* GetAnimName(unsigned int animId, bool* found);
};

class SoundEmitter {
public:
    void SetFromRotation(void* quat);
};

class AnimModel {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void SetOrientation(void* orientation);
};

class AnimModelLods {
public:
    int pad0;
    AnimModel* currentModel;
};

class AnimTbi {
public:
    static AnimTbi* Acquire(void* name);
};

// From src/Animation/0x0069F620_AnimBase_SetWeightRequest.cpp
// FUNCTION: 0x0069F620
void AnimBaseWeightRequestLayout::SetWeightRequest(int slot, int mode, float value, float blend)
{
    weightRequests.SetRequest(slot, mode, value, blend);
}

// From src/Animation/0x00A5C840_AnimBase_SetWeightById.cpp
// FUNCTION: 0x00A5C840
bool AnimBase::SetWeightById(unsigned int animId, float weight, float blendTime, void* extra)
{
    bool found = false;
    if (animId == 0) {
        return false;
    }
    void* name = GdaTables::GetAnimName(animId, &found);
    if (found) {
        found = SetWeight(name, weight, blendTime, extra);
    }
    return found;
}

// From src/Animation/0x00A5C8A0_AnimBase_SetBlendCurveById.cpp
// FUNCTION: 0x00A5C8A0
bool AnimBase::SetBlendCurveById(unsigned int animId, void* curve, bool fadeIn, void* extra)
{
    bool found = false;
    if (animId == 0) {
        return false;
    }
    void* name = GdaTables::GetAnimName(animId, &found);
    if (found) {
        found = SetBlendCurve(name, curve, fadeIn, extra);
    }
    return found;
}

// From src/Animation/0x00A5CCC0_AnimBase_SetOrientation.cpp
// FUNCTION: 0x00A5CCC0
bool AnimBase::SetOrientation(void* orientation)
{
    AnimModel* model = modelLods->currentModel;
    bool result = false;
    if (model) {
        model->SetOrientation(orientation);
        result = true;
    }
    SoundEmitter* emitter = voiceEmitter;
    if (emitter) {
        emitter->SetFromRotation(orientation);
    }
    return result;
}

// From src/Animation/0x00A5D5A0_AnimBase_LoadTransitionMap.cpp
// FUNCTION: 0x00A5D5A0
void AnimBase::LoadTransitionMap(void* name)
{
    AnimTbi* tbi = AnimTbi::Acquire(name);
    if (transitionMap != 0) {
        ReleaseTransitionMap();
    }
    transitionMap = tbi;
}
