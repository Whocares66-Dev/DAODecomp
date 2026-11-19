// Candidate for 0x007CFCA0 EC::Cutscene::Actor::ActionSetGore::Update.
#include <windows.h>

class ScriptBackend;

class CAppearance {
public:
    void SetGore(float gore);
};

class CCCreature {
public:
    char pad0[0x7b0];
    CAppearance* appearance;
    bool ApplyGoreLevel(ScriptBackend* backend);
};

void SetModelGoreThreshold(void* model, float goreLevel);

namespace EC {
namespace Cutscene {
namespace Actor {
class Actor {
public:
    void* GetMappedCreature();
    void* GetEntity();
};

class Action {
public:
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

class ActionSetGore : public EC::Cutscene::Actor::Action {
public:
    ActionSetGore(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    float unk28;
};
}
}
}

// FUNCTION: 0x007CFCA0
void EC::Cutscene::Actor::ActionSetGore::Update(float dt, float tLocal)
{
    CCCreature* creature = (CCCreature*)actor->GetMappedCreature();
    if (creature != 0 && creature->appearance != 0) {
        creature->appearance->SetGore(unk28);
        creature->ApplyGoreLevel((ScriptBackend*)creature->appearance);
        return;
    }
    void* entity = actor->GetEntity();
    if (entity != 0) {
        SetModelGoreThreshold(entity, unk28);
    }
}
