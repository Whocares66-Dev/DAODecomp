namespace Graphics { class ISceneInstance; }
// Candidate for 0x007D4220 EC::Cutscene::Actor::SetVisible.

namespace Graphics {
class IBaseObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24();
    virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38();
    virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C(); virtual void vf60();
    virtual void vf64(); virtual void vf68(); virtual void vf6C(); virtual void vf70(); virtual void vf74();
    virtual void vf78(); virtual void vf7C(); virtual void vf80(); virtual void vf84(); virtual void vf88();
    virtual void vf8C(); virtual void vf90(); virtual void vf94(); virtual void vf98();
    virtual void vf9C(bool on);
    virtual void vfA0(bool on);
    virtual unsigned int GetFlags();
    virtual void vfA8(); virtual void vfAC(); virtual void vfB0(); virtual void vfB4(); virtual void vfB8();
    virtual void vfBC(); virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC(); virtual void vfE0();
    virtual void vfE4(); virtual void vfE8(); virtual void vfEC(); virtual void vfF0(); virtual void vfF4();
    virtual void vfF8(); virtual void vfFC(); virtual void vf100(); virtual void vf104(); virtual void vf108();
    virtual void vf10C(); virtual void vf110(); virtual void vf114(); virtual void vf118(); virtual void vf11C();
    virtual void vf120(); virtual void vf124(); virtual void vf128(); virtual void vf12C();
    virtual void vf130(bool on);
};

}
class AnimBase {
public:
    virtual void vf00();
    virtual void AddToScene(Graphics::ISceneInstance* scene);
    virtual void RemoveFromScene();
};

class SEffectsHolder {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24();
    virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38();
    virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual AnimBase* GetAnimation();
};

class CCCreature {
public:
    char pad0[0x70];
    SEffectsHolder effects;
    void SetEffectsActive(bool run);
};

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
class ECList { public: int Contains(void* value); };
template<class T> class ECDynArray {
public:
    int unk0; T* first; T* last; T* end;
    static T s_default;
    __forceinline unsigned Count() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& Checked(unsigned i) const { if (!(i < Count())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T* At(unsigned i) const { if (i < Count()) return &Checked(i); return &s_default; }
};
template<class T> T ECDynArray<T>::s_default;
}
namespace Graphics {
class ISceneInstance {
public:
    ECBase::ECList* GetObjects();
    void AddObject(IBaseObject* p, bool flag);
    void RemoveObject(IBaseObject* p, bool flag);
};
}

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
        for (; i < player->actors.Count(); ++i) {
            if (*player->actors.At(i) == 0) continue;
            Actor* other = *player->actors.At(i);
            int target = other->GetCrustTarget();
            if (target != -1 && target == actorId) {
                unsigned char on = m->GetFlags() & 1;
                bool isOn = (on == 1);
                if (isOn == visible)
                    return;
                if (visible)
                    m->vf9C(true);
                else
                    m->vfA0(true);
                m->vf130(true);
                return;
            }
        }
        Graphics::ISceneInstance* scene = player->scene;
        if (scene != 0) {
            m = GetModelHandle();
            if (m != 0) {
                int local = (int)m - 8;
                int contained = scene->GetObjects()->Contains(&local);
                if ((unsigned char)contained == 1 && visible == true) return;
                if ((unsigned char)contained == 0 && visible == false) return;
                {
                    CCCreature* c = GetMappedCreature();
                    AnimBase* e;
                    if (c != 0)
                        e = c->effects.GetAnimation();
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

