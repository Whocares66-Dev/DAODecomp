// Candidate for 0x0069A950 CCObject::SetVisible.

class CCObject;
class Scene;
class CCArea {
public:
    int pad0[0x62c / 4];
    Scene* scene;
};

namespace SmartData {
class Attribute {
public:
    int pad[0x1B];
    unsigned int Get();
};
}

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void ApplyAllEffects(unsigned char param_1);
};

class ClientAIMaster {
public:
    int AddObject(CCObject* object);
    int UnregisterObject(CCObject* object);
};

class CClientExoApp {
public:
    int pad0[0x31];
    ClientAIMaster* clientAIMaster;
    int GetGameMode();
    CCArea* GetAreaById(unsigned int id);
    bool IsObjectInDialogOrCutscene(unsigned int objectId);
};

extern CClientExoApp* g_clientExoApp;

class Input {
public:
    static Input* Get();
    bool IsDown(const int& key);
};


class CCObject {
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
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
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
    virtual void vfB0();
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
    virtual void AddToScene(Scene* scene);
    virtual void ResetVisualState();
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
    virtual void SetVisible(bool show);
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void UpdatePlotMarker();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void UpdateInteractionMarker(bool force, bool unused);
    virtual void vf1AC();
    virtual void vf1B0();
    virtual void vf1B4();
    virtual void vf1B8();
    virtual void vf1BC();

    SmartData::Attribute attr4;
    SEffectsHolder fx70;
    char pad1[0x1AC - 0x74];
    unsigned char visible;
    char pad2[0x254 - 0x1AD];
    unsigned int areaId;
    char pad3[0x431 - 0x258];
    unsigned char registeredInWorld;

    void SetVisibilityTarget(unsigned char visible);
    void SetVisibilityImmediate(unsigned char visible);
    void UpdateFade();
    void ApplyShownInRoomFlag();
};

// FUNCTION: 0x0069A950
void CCObject::SetVisible(bool show)
{
    if (visible == (unsigned char)show) {
        return;
    }
    int mode = g_clientExoApp->GetGameMode();
    bool immediate;
    if (mode == 0 || mode == 1) {
        immediate = true;
    } else {
        immediate = false;
    }
    visible = (unsigned char)show;
    if (show) {
        if (registeredInWorld == 0) {
            g_clientExoApp->clientAIMaster->AddObject(this);
            registeredInWorld = 1;
        }
        CCArea* area = g_clientExoApp->GetAreaById(areaId);
        if (area != 0) {
            AddToScene(area->scene);
            if (!g_clientExoApp->IsObjectInDialogOrCutscene(attr4.Get())) {
                fx70.ApplyAllEffects(0);
            }
            if (immediate) {
                SetVisibilityTarget(1);
            } else {
                SetVisibilityImmediate(1);
            }
        }
    } else {
        if (immediate) {
            SetVisibilityTarget(0);
        } else {
            SetVisibilityImmediate(0);
            if (registeredInWorld != 0) {
                g_clientExoApp->clientAIMaster->UnregisterObject(this);
                registeredInWorld = 0;
            }
            ResetVisualState();
        }
    }
    UpdateFade();
    UpdatePlotMarker();
    bool first = Input::Get()->IsDown(0x2d);
    bool second = Input::Get()->IsDown(0x2d);
    UpdateInteractionMarker(first, second);
    ApplyShownInRoomFlag();
}
