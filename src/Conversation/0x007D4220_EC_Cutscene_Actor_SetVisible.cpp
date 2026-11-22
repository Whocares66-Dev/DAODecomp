#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
// Isolate the incompatible one-parameter STL stand-in in this header.
#define std EffectsStd
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#undef std

// Candidate for 0x007D4220 EC::Cutscene::Actor::SetVisible.

class AnimBase {
public:
    virtual void vf00();
    virtual void AddToScene(Graphics::ISceneInstance* scene);
    virtual void RemoveFromScene();
};

class CCCreature {
public:
    char pad0[0x70];
    __forceinline SEffectsHolder* GetEffects() { return reinterpret_cast<SEffectsHolder*>(pad0 + 0x70); }
    void SetEffectsActive(bool run);
};

namespace ECBase { template<class T> T ECDynArray<T>::s_default; }

namespace EC {
namespace Cutscene {
class Actor;
}
}

class CutscenePlayer {
public:
    char pad0[0x1C];
    Graphics::ISceneInstance* scene;
    char pad1[0x1C8 - 0x20];
    ECBase::ECDynArray<EC::Cutscene::Actor*> actors;
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    char pad0[0x1C];
    int actorId;
    char pad1[0x150 - 0x20];
    CutscenePlayer* player;
    char pad2[0x508 - 0x154];
    int crustTarget;
    __forceinline int GetCrustTarget() const { return crustTarget; }

    Graphics::IBaseObject* GetModelHandle();
    CCCreature* GetMappedCreature();
    AnimBase* GetEntity();
    void SetVisible(bool visible);
};
}
}

// FUNCTION: 0x007D4220
void EC::Cutscene::Actor::SetVisible(bool visible)
{
    Graphics::IBaseObject* m = GetModelHandle();
    if (m == 0)
        return;
    {
        unsigned i = 0;
        for (; i < player->actors.size(); ++i) {
            if (player->actors.At(i) == 0) continue;
            Actor* other = player->actors.At(i);
            int target = other->GetCrustTarget();
            if (target != -1 && target == actorId) {
                unsigned char on = m->GetFlags() & 1;
                bool isOn = (on == 1);
                if (isOn == visible)
                    return;
                if (visible)
                    m->SetFlagBits(1);
                else
                    m->ClearFlagBits(1);
                // The verified header leaves this slot without its observed bool argument.
                typedef void (__thiscall *VisibilitySlot)(Graphics::IBaseObject*, bool);
                (*reinterpret_cast<VisibilitySlot**>(m))[0x130 / sizeof(void*)](m, true);
                return;
            }
        }
        Graphics::ISceneInstance* scene = player->scene;
        if (scene != 0) {
            m = GetModelHandle();
            if (m != 0) {
                int local = (int)m - 8;
                typedef ECBase::ECList<GraphicsStructures::Object*> ObjectList;
                typedef int (ObjectList::*ContainsByte)(void*);
                int contained = (scene->GetObjects()->*reinterpret_cast<ContainsByte>(&ObjectList::Contains))(&local);
                if ((unsigned char)contained == 1 && visible == true) return;
                if ((unsigned char)contained == 0 && visible == false) return;
                {
                    CCCreature* c = GetMappedCreature();
                    AnimBase* e;
                    if (c != 0)
                        e = reinterpret_cast<AnimBase*>(c->GetEffects()->GetAnimation());
                    else
                        e = GetEntity();
                    if (e != 0) {
                        if (visible == true) {
                            e->AddToScene(scene);
                            if (c != 0) {
                                c->SetEffectsActive(true);
                                return;
                            }
                        } else {
                            e->RemoveFromScene();
                            if (c != 0) {
                                c->SetEffectsActive(false);
                                return;
                            }
                        }
                    } else {
                        if (visible == true) {
                            scene->AddObject(m, 1);
                            return;
                        }
                        scene->RemoveObject(m, false);
                    }
                }
            }
        }
    }
}

