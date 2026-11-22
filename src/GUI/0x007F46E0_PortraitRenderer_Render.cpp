// Renders a creature portrait, optionally selecting a preset portrait or camera.
namespace std {
class wstring {
public:
    char pad0[20];
    unsigned size;
    int capacity;
    wstring();
    ~wstring();
};
}
namespace ECBase {
class ECString {
public:
    int pad0[7];
    bool operator==(const ECString& other);
    bool operator!=(ECString* other);
};
}
class AnimBase {
public:
    bool SetAnimationTimeById(int animId, float time);
    int pad0[6];
    int* unk18;
};
class PortraitProperties {
public:
    int pad0[22];
    float unk58, unk5C, unk60, unk64, unk68;
    int pad6C[4];
    float expressionTime;
};
namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class Lookup, class Storage, class Notification>
class Attribute {
public:
    T* Get();
    int pad0;
};
template<class Lookup, class Storage, class Notification>
class Attribute<ECBase::ECString, Lookup, Storage, Notification> {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08();
    virtual void vf0C(); virtual void vf10(); virtual void vf14();
    virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void NotifyObservers();
    virtual void vf28(); virtual void vf2C(); virtual void vf30();
    virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48();
    virtual void vf4C(); virtual void vf50();
    virtual void Set(const std::wstring& value);
    ECBase::ECString* Get();
};
}
class CAppearance {
public:
    int pad0[22];
    unsigned short appearanceType;
    __forceinline unsigned short GetType() const { return appearanceType; }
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

class CCCreature : public CCObject {
public:
    char pad74[0xB8 - 0x74];
    ECBase::ECString tag;
    char padD4[0x4C0 - 0xD4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
        SmartData::InternalStorage, SmartData::ObserverNotification> portrait;
    char pad4C4[0x598 - 0x4C4];
    SmartData::Attribute<PortraitProperties, SmartData::NoMemberLookup,
        SmartData::InternalStorage, SmartData::ObserverNotification> portraitProperties;
    char pad59C[0x7B0 - 0x59C];
    CAppearance* appearance;
    char pad7B4[0xD20 - 0x7B4];

    unsigned char GetGender();
    __forceinline const CAppearance& GetAppearance() const { return *appearance; }
    __forceinline ECBase::ECString* GetTag() { return &tag; }
};
class C2DASource {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08();
    virtual void vf0C(); virtual void vf10();
    virtual int GetRowCount();
    virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38();
    virtual void vf3C();
    virtual bool GetStringByRowIndex(int row, int column, std::wstring* out);
    virtual void vf44();
    virtual bool GetIntByRowIndex(int row, int column, int* out);
};
class GdaStore {
public:
    C2DASource* FindTable(unsigned tableId);
};
class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;
extern ECBase::ECString g_TagPaperdoll, g_TagPlayer;
namespace Graphics {
class ISceneInstance {
public:
    int pad0[4];
    char unk10;
    char unk11;
};
}
class PortraitRenderer {
public:
    char pad0[0x18];
    Graphics::ISceneInstance* unk18;
    int unk1C;
    CCCreature creature;
    CCCreature* sourceCreature;
    char setUp;
    int cameraRow;
    std::wstring textureName;

    void Setup();
    void RefreshClone(CAppearance* appearance);
    void PlaceCamera(float, float, float, float, float, float, float, float);
    unsigned char Render(char refreshClone, char placeCamera, char usePresetPortrait);
};

// FUNCTION: 0x007F46E0
unsigned char PortraitRenderer::Render(char refreshClone, char placeCamera, char usePresetPortrait)
{
    if (!sourceCreature || !sourceCreature->GetAnimation() ||
        !sourceCreature->GetAnimation()->unk18[1] || !sourceCreature->appearance)
        return 0;

    if (usePresetPortrait) {
        C2DASource* table = g_rules->gdaStore->FindTable(7);
        std::wstring name;
        if (table) {
            int count = table->GetRowCount();
            for (int row = 1; row < count; ++row) {
                int value;
                if (table->GetIntByRowIndex(row, 0x52bea01, &value) == true &&
                    value == sourceCreature->GetAppearance().GetType()) {
                    table->GetStringByRowIndex(row, 0x66b0206f, &name);
                    break;
                }
            }
        }
        if (name.size > 0) {
            sourceCreature->portrait.Set(name);
            sourceCreature->portrait.NotifyObservers();
            return 1;
        }
    }

    Setup();
    if (*sourceCreature->portrait.Get() != (ECBase::ECString*)&textureName) {
        sourceCreature->portrait.Set(textureName);
        sourceCreature->portrait.NotifyObservers();
    }
    if (refreshClone == 1) {
        RefreshClone(sourceCreature->appearance);
    } else {
        int animId = 0x2a5;
        if (sourceCreature->GetGender() == 2)
            animId = 0x2a6;
        creature.Play(animId, 0.0f, -1.0f, true);
        creature.GetAnimation()->SetAnimationTimeById(
            animId, sourceCreature->portraitProperties.Get()->expressionTime);
    }
    if (placeCamera == 1) {
        if (*sourceCreature->GetTag() == g_TagPaperdoll ||
            *sourceCreature->GetTag() == g_TagPlayer) {
            CCCreature* cameraCreature = sourceCreature;
            PlaceCamera(cameraCreature->portraitProperties.Get()->unk58,
                cameraCreature->portraitProperties.Get()->unk5C,
                cameraCreature->portraitProperties.Get()->unk60,
                cameraCreature->portraitProperties.Get()->unk68,
                (float)(cameraCreature->portraitProperties.Get()->unk64 * -1.0),
                65505.0f, 65505.0f, 65505.0f);
        } else {
            PlaceCamera(65505.0f, 65505.0f, 65505.0f, 65505.0f,
                65505.0f, 65505.0f, 65505.0f, 65505.0f);
        }
    }
    unk18->unk11 = 1;
    return 1;
}
