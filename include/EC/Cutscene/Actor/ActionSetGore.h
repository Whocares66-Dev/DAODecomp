#pragma once
#include <windows.h>

// Declare this action and its actor helpers beside the existing nested action.
#define ActionSpeakLine ActionSpeakLine; class ActionSetGore; \
    void* GetMappedCreature(); void* GetEntity()
#include "EC/Cutscene/Actor/Action.h"
#undef ActionSpeakLine

namespace EC { namespace Cutscene {
class Actor::ActionSetGore : public Actor::Action {
public:
    ActionSetGore(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    float unk28;
};
} }

// The recovered constructor passes both base arguments as void pointers.
#define Action(reader, actor) Action(static_cast<Gff4::StructReader*>(reader), \
                                    static_cast<EC::Cutscene::Actor*>(actor))
