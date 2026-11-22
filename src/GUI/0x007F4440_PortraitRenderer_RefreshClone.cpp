class AnimBase {
public:
    bool SetAnimationTimeById(int animId, float time);
};

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimBase* GetAnimation();
};

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    int pad4[5];
};
namespace SmartData {
class SmartObject { public: virtual void* GetClassInfo(); int pad4[21]; };
}
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void Play(int animId, float a, float b, bool c);
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual bool SetModelLodLevel(int lod);
    bool CreateAnimBase(int arg);
    void SetUnavailableLevels(unsigned int mask);
    void ResetFade();
};

class __declspec(align(16)) CAppearance {
public:
    __forceinline unsigned short GetType() const { return appearanceType; }
    CAppearance(const CAppearance& other);
    virtual ~CAppearance();
    void SetSlotBaseItem(unsigned char slot, unsigned short baseItem);
    void SetSlotVariation(unsigned char slot, unsigned char variation);
    char pad0[0x58 - 4];
    unsigned short appearanceType;
    unsigned short originalAppearanceType;
    char pad1[0x1EC - 0x5C];
};

class MovementController {
public:
    void SetAppearanceType(unsigned short appearanceType, unsigned char gender);
};

struct ScriptVariableKey {
    unsigned int unk0;
    unsigned int unk4;
};

class ScriptVariableTable {
public:
    void ForScript_SetLocalInt(const ScriptVariableKey& key, int value, int create, bool flag);
};

class PortraitProperties {
public:
    char pad0[0x7C];
    float expressionTime;
};
namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class Lookup, class Storage, class Notification> class Attribute {
public:
    T* Get();
};
}

class AnimBaseWield : public AnimBase {};
bool __cdecl SetModelGoreThreshold(AnimBaseWield* model, float goreLevel);

class CCCreature : public CCObject {
public:
    char pad1[0x2e0 - 0x74];
    ScriptVariableTable scriptBackend;
    char pad2[0x598 - 0x2e0 - 1];
    SmartData::Attribute<PortraitProperties, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> portraitProperties;
    char pad3[0x7b0 - 0x598 - 1];
    CAppearance* appearance;
    char pad4[0xa30 - 0x7b0 - 4];
    MovementController movementController;
    char pad5[0xd20 - 0xa30 - 1];
    bool ForScript_IsHumanoid();
    __forceinline const CAppearance& GetAppearance() const { return *appearance; }
    unsigned char GetGender();
    int LoadAppearance(CAppearance* a, int b, int c, int d);
};

namespace TexManager {
class TextureManager {
public:
    char pad0[0xa8];
    unsigned char field_0xa8;
    static TextureManager* Get();
};
}

namespace Graphics { class ISceneInstance; }
class PortraitRenderer {
public:
    char pad0[0x18];
    Graphics::ISceneInstance* unk18;
    char pad1[0x20 - 0x1c];
    CCCreature creature;
    CCCreature* sourceCreature;
    unsigned char setUp;
    int cameraRow;
    void RefreshClone(CAppearance* appearance);
};

// FUNCTION: 0x007F4440
void PortraitRenderer::RefreshClone(CAppearance* appearance)
{
    static float s_expressionTimeOverride;
    if (sourceCreature != 0 && unk18 != 0) {
        if (appearance == 0) {
            appearance = sourceCreature->appearance;
        }
        CAppearance local(*appearance);
        local.SetSlotBaseItem(5, 0xffff);
        local.SetSlotVariation(5, 0xff);
        local.SetSlotBaseItem(3, 0xffff);
        local.SetSlotVariation(3, 0xff);
        local.SetSlotBaseItem(4, 0xffff);
        local.SetSlotVariation(4, 0xff);
        unsigned short appearanceType = sourceCreature->GetAppearance().GetType();
        creature.movementController.SetAppearanceType(appearanceType, sourceCreature->GetGender());
        creature.CreateAnimBase(8);
        creature.SetUnavailableLevels(0xe);
        creature.SetModelLodLevel(0);
        ScriptVariableKey key;
        key.unk0 = 0;
        key.unk4 = 11;
        creature.scriptBackend.ForScript_SetLocalInt(key, 1, 1, true);
        unsigned char saved = TexManager::TextureManager::Get()->field_0xa8;
        TexManager::TextureManager::Get()->field_0xa8 = 0;
        creature.LoadAppearance(&local, 0, 0, 1);
        TexManager::TextureManager::Get()->field_0xa8 = saved;
        SetModelGoreThreshold(static_cast<AnimBaseWield*>(creature.GetAnimation()), 0.0f);
        creature.ResetFade();
        CAppearance* pa = sourceCreature->appearance;
        unsigned short cur = pa->appearanceType;
        unsigned short orig = pa->originalAppearanceType;
        if (cur == orig &&
            ((CCCreature* volatile&)sourceCreature)->ForScript_IsHumanoid()) {
            int animId = 0x2a5;
            if (sourceCreature->GetGender() == 2) {
                animId = 0x2a6;
            }
            creature.Play(animId, 0.0f, -1.0f, true);
            if (s_expressionTimeOverride != 0.0f) {
                creature.GetAnimation()->SetAnimationTimeById(animId, s_expressionTimeOverride);
            } else {
                creature.GetAnimation()->SetAnimationTimeById(animId, sourceCreature->portraitProperties.Get()->expressionTime);
            }
        }
    }
}

