#include <new>
class CCCreature;
class CCCreatureStats;
class CAppearance;
namespace SmartData {
template<class T> class Attribute {
public:
   T Get();
    int pad[4];
};
}
class AnimBase {
public:
    int pad[0x160/4];
    void (*modelActivatedCallback)(unsigned int, int);
    unsigned int modelActivatedCallbackArg;
    unsigned int UnavailableLevels();
};

class SEffectsHolder {
public:

    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual AnimBase* GetAnimation();
    virtual int GetModelLodLevel();
};

class CAppearance {
public:
    virtual ~CAppearance();
    char pad[0x50-4];
    unsigned char gender;
    char pad2[7];
    unsigned short appearanceType;
    char pad3[0x1f0-0x5a];
    __forceinline unsigned short GetAppearanceType() const {
        unsigned int row = appearanceType;
        return (unsigned short)row;
    }
    CAppearance();
    void CopyFrom(const CAppearance*);
    static bool IsCombatHumanoid(int);
};

class CCCreatureStats {
public:
    void CheckModalAbilities(char, unsigned int, char);
};

class CProjectileManager {
public:
    void RemoveProjectilesStuckInTarget(unsigned int);
};

class CClientExoApp {
public:
    char pad[0x104];
    CProjectileManager* projectileManager;
    int GetControlledCreatureId();
    int GetGameMode();
};

class LodManager {
public:
    int BandOfObject(CCCreature*, int);
};
extern CClientExoApp* g_clientExoApp;
extern LodManager g_lodManager;
bool BuildAppearanceModel(CAppearance*, AnimBase*, bool, unsigned int);
class CCObject {
public:

    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void RemoveVisualEffects();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual bool SetModelLodLevel(int);
    SmartData::Attribute<unsigned int> id;
    char pad0[0x70-0x14];
    SEffectsHolder effects;
    char pad1[0x240-0x74];
    int lodClass;
    char pad2[0x7b0-0x244];
    CAppearance* appearance;
    bool modelBuildAllowed;
    char pad3[3];
    CAppearance* appearanceSnapshot;
    CAppearance* unk7BC;
    bool unk7C0, unk7C1, unk7C2;
    char pad4;
    SmartData::Attribute<CCCreatureStats*> stats;
    void SetSceneControlled(unsigned int);
};

class CCCreature : public CCObject {
public:
    static void OnModelLoadedCallback(unsigned int, int);
    void ReloadHeldItemModels();
    void AddWeaponAnimationTrees(int);
    bool BuildModel(CAppearance*, bool, bool, bool);
    bool SetAppearance(CAppearance*, bool, bool, bool);
};

// FUNCTION: 0x006C1400
bool CCCreature::SetAppearance(CAppearance* requested, bool async, bool flag, bool force)
{
    if (!modelBuildAllowed)
        return true;
    if (!requested)
        return true;

    AnimBase* anim = effects.GetAnimation();
    if (!anim)
        return false;

    bool changed;
    if (force || appearance->GetAppearanceType() != requested->GetAppearanceType())
        goto differentAppearance;
    {
        unsigned char currentGender = appearance->gender;
        unsigned char requestedGender = requested->gender;
        if (currentGender != requestedGender)
            goto differentAppearance;
    }
    changed = false;
    goto appearanceCompared;

differentAppearance:
    changed = true;
appearanceCompared:
    bool rebuild = !flag;
    if (rebuild) {
        SetSceneControlled(1);
        if (effects.GetModelLodLevel() == -1) {
            if (id.Get() == g_clientExoApp->GetControlledCreatureId()) {
                SetModelLodLevel(0);
            } else if (g_clientExoApp->GetGameMode() == 9) {
                SetModelLodLevel(g_lodManager.BandOfObject(this, 1));
            } else {
                for (int level = 3; level > -1; --level) {
                    if (!(anim->UnavailableLevels() & (1 << level))) {
                        SetModelLodLevel(level);
                        break;
                    }
                }
                if (effects.GetModelLodLevel() == -1)
                    SetModelLodLevel(3);
            }
        }

        lodClass = 1;
        unsigned int objectId = id.Get();
        anim->modelActivatedCallback = OnModelLoadedCallback;
        anim->modelActivatedCallbackArg = objectId;

        if (changed) {
            if (!force)
                stats.Get()->CheckModalAbilities(0, 0, 1);
            unsigned int targetId = id.Get();
            CProjectileManager* projectiles = g_clientExoApp->projectileManager;
            projectiles->RemoveProjectilesStuckInTarget(targetId);
            RemoveVisualEffects();
            ReloadHeldItemModels();
            unsigned int row = ((CAppearance* volatile&)requested)->appearanceType;
            if (!CAppearance::IsCombatHumanoid((unsigned short)row))
                AddWeaponAnimationTrees(2);
        }

        CAppearance* modelAppearance = (CAppearance* volatile&)requested;
        if (async) {
            unk7BC = new CAppearance;
            unk7BC->CopyFrom(requested);
            modelAppearance = unk7BC;
            unk7C0 = changed;
            unk7C1 = rebuild;
            unk7C2 = flag;
        }
        if (!BuildAppearanceModel(modelAppearance, anim, async, id.Get())) {
            if (unk7BC) {
                delete unk7BC;
                unk7BC = 0;
            }
            return false;
        }
    }

    if (!async || !rebuild)
        return BuildModel((CAppearance* volatile&)requested, changed, rebuild, flag);
    return true;
}
