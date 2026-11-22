#include "Renderer/FBFloat32Resource.h"
#include "Math/VectorUA4f.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <new>

namespace Renderer {
class FrameBufferEffect {
public:
    void SetEnabled(bool enabled);
};
class FrameBufferEffects {
public:
    void Add(FrameBufferEffect* effect, unsigned char sort);
};
}

class Core {
public:
    template <class T>
    void VectorRemoveValue(T* value);
};

extern Core g_screenFrameBufferEffects;

namespace EC { namespace Cutscene { class Actor; } }
class CutscenePlayer {
public:
    char pad0[0x1d8];
    EC::Cutscene::Actor* cameraActor;
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    char pad0[0x24];
    unsigned char master;
    char pad1[0x150 - 0x25];
    CutscenePlayer* player;

struct KeyEl {
    Renderer::FBFloat32Resource* res;
    float def;
    signed char curve;
};

struct ParamEl {
    void* target;
    float v[4];
    signed char curves[4];
};

class Action {
public:
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused(bool paused);
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual int WantsSubsteps();
    virtual void OnBind();
    float start;
    float stop;
    unsigned char type;
    unsigned char category;
    char pad0[2];
    Actor* actor;
    char pad1[0x28 - 0x14];
    float EvalCurve(int curveIndex, float tLocal);
};

class ActionFrameBufferEffect : public Action {
public:
    virtual ~ActionFrameBufferEffect();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    Renderer::FrameBufferEffect* effect;
    Renderer::FrameBufferResource* timeResource;
    unsigned char addedToScreenList;
    char pad2[0x38 - 0x31];
    KeyEl* keyBegin;
    KeyEl* keyEnd;
    char pad3[8];
    ParamEl* paramBegin;
    ParamEl* paramEnd;

    static KeyEl s_emptyKey;
    static ParamEl s_emptyParameter;

    __forceinline KeyEl* KeyAt(unsigned i, int off) {
        _ReadWriteBarrier();
        if (i < (keyBegin == 0 ? 0u : (unsigned)(keyEnd - keyBegin))) {
            _ReadWriteBarrier();
            return (KeyEl*)((char*)keyBegin + off);
        }
        return &s_emptyKey;
    }
    __forceinline KeyEl* DefaultAt(unsigned i, int off) {
        _ReadWriteBarrier();
        if (i < (keyBegin == 0 ? 0u : (unsigned)(keyEnd - keyBegin))) {
            _ReadWriteBarrier();
            KeyEl* found = (KeyEl*)((char*)keyBegin + off);
            _ReadWriteBarrier();
            return found;
        }
        _ReadWriteBarrier();
        return &s_emptyKey;
    }
    __forceinline KeyEl* KeyAtUncached(unsigned i, int off) {
        if (i < (keyBegin == 0 ? 0u : (unsigned)(keyEnd - keyBegin))) {
            _ReadWriteBarrier();
            return (KeyEl*)((char*)keyBegin + off);
        }
        return &s_emptyKey;
    }
    __forceinline ParamEl* ParamAt(unsigned j, int off) {
        _ReadWriteBarrier();
        if (paramBegin == 0 || j >= (unsigned)(paramEnd - paramBegin))
            return &s_emptyParameter;
        _ReadWriteBarrier();
        return (ParamEl*)((char*)paramBegin + off);
    }
    __forceinline ParamEl* ParamAtTarget(unsigned j, int off) {
        _ReadWriteBarrier();
        if (j < (paramBegin == 0 ? 0u : (unsigned)(paramEnd - paramBegin))) {
            _ReadWriteBarrier();
            return (ParamEl*)((char*)paramBegin + off);
        }
        return &s_emptyParameter;
    }
};

};
}
}

// FUNCTION: 0x007D4500
void EC::Cutscene::Actor::ActionFrameBufferEffect::Update(float dt, float tLocal)
{
    if (effect == 0)
        return;
    if (addedToScreenList == 0) {
        ((Renderer::FrameBufferEffects*)&g_screenFrameBufferEffects)->Add(effect, 1);
        addedToScreenList = 1;
    }
    Actor* ac = actor;
    effect->SetEnabled(ac->master != 0 || ac->player->cameraActor == actor);

    unsigned i = 0;
    int off = 0;
    for (; i < (keyBegin == 0 ? 0u : (unsigned)(keyEnd - keyBegin)); i++, off += 12) {
        KeyEl* valueKey = DefaultAt(i, off);
        float value = valueKey->def;
        if (KeyAtUncached(i, off)->curve != -1) {
            value = EvalCurve(KeyAt(i, off)->curve, tLocal);
        }
        KeyAt(i, off)->res->SetValue(value);
    }

    unsigned j = 0;
    int off2 = 0;
    for (; j < (paramBegin == 0 ? 0u : (unsigned)(paramEnd - paramBegin)); j++, off2 += 24) {
        ParamEl p = *ParamAt(j, off2);
        for (int k = 0; k < 4; k++) {
            int c = p.curves[k];
            if (c != -1)
                p.v[c] = EvalCurve(c, tLocal);
        }
        Math::VectorUA4f tmp(p.v);
        ((Math::VectorUA4f*)((char*)ParamAtTarget(j, off2)->target + 0x2c))->Math::VectorUA4f::VectorUA4f((const void*)&tmp);
    }

    if (timeResource != 0) {
        switch (timeResource->kind) {
        case 3: ((Renderer::FBFloat32Resource*)timeResource)->SetValue(tLocal); break;
        case 5: ((Renderer::FBFloat32Resource*)timeResource)->rangeMin = tLocal; break;
        }
    }
    float duration = stop - start;
    if (tLocal >= duration) {
        void* e = effect;
        g_screenFrameBufferEffects.VectorRemoveValue<void*>(&e);
        addedToScreenList = 0;
    }
}
