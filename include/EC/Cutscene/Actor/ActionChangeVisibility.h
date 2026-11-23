#pragma once

#include "EC/Cutscene/Actor/Action.h"
#include "Gff4/StructReader.h"

namespace EC { namespace Cutscene {
class VisibilityProvider {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26();
    virtual bool IsVisible();
};
class Creature {
public:
    char pad0[0x70];
    VisibilityProvider visibility;
};
} }

namespace EC { namespace Cutscene {
class Actor::ActionChangeVisibility : public Actor::Action {
public:
    ActionChangeVisibility(void* gffStruct, void* actor);
    virtual ~ActionChangeVisibility();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    bool visible;
};
} }
