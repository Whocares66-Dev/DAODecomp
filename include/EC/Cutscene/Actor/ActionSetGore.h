#pragma once
#include <windows.h>
#include "Gff4/TemplateView.h"

namespace Gff4 {
class StructReader {
public:
    void* GetTemplateView(void* out);
    float ReadFloat(void* field, float* defaultValue);
};
}

namespace EC { namespace Cutscene { namespace Actor {
class Actor {
public:
    void* GetMappedCreature();
    void* GetEntity();
};
class Action {
public:
    Action(void* reader, void* actor);
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused();
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual void WantsSubsteps();
    virtual void OnBind();
    char pad4[0xc];
    Actor* actor;
    char pad14[0x14];
};
class ActionSetGore : public Action {
public:
    ActionSetGore(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    float unk28;
};
} } }
