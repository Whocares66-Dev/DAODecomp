// Candidate for 0x0070D170 GameModeExplore::UpdateHoverObject.

extern int g_selectedTarget;

namespace SmartData {
class Attribute {
public:
    int Get();
    int pad0;
};
}

class IGUISystem {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55();
    virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59(); virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63();
    virtual void vf64(); virtual void vf65(); virtual void vf66(); virtual void vf67(); virtual void vf68(); virtual void vf69(); virtual void vf70();
    virtual bool ReturnFalse_11C();
};

class CCObject {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26();
    virtual bool IsActive();
};

class CCCreature {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55();
    virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59(); virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63();
    virtual void vf64(); virtual void vf65(); virtual void vf66(); virtual void vf67(); virtual void vf68(); virtual void vf69(); virtual void vf70(); virtual void ReturnFalse_11C();
    virtual void vf72(); virtual void vf73(); virtual void vf74(); virtual void vf75(); virtual void vf76(); virtual void vf77(); virtual void vf78(); virtual void vf79();
    virtual void vf80(); virtual void vf81(); virtual void vf82(); virtual void vf83(); virtual void vf84(); virtual void vf85(); virtual void vf86(); virtual void vf87();
    virtual void vf88(); virtual void vf89(); virtual void vf90(); virtual void vf91(); virtual void vf92(); virtual void vf93(); virtual void vf94(); virtual void vf95();
    virtual void vf96(); virtual void vf97(); virtual void vf98(); virtual void vf99(); virtual void vf100(); virtual void vf101(); virtual void vf102(); virtual void vf103();
    virtual void vf104(); virtual void vf105(); virtual void vf106(); virtual void vf107(); virtual void vf108(); virtual void vf109(); virtual void vf110(); virtual void vf111();
    virtual void vf112(); virtual void vf113(); virtual void vf114(); virtual void vf115();
    virtual int IsDead();
    SmartData::Attribute attr4;
    char pad0[0x70 - 8];
    CCObject sub70;
    char pad1[0x23c - 0x74];
    unsigned char unk23C;
    bool HasLootableBodyBag();
};

class CPlaceable {
public:
    char pad0[0x70];
    CCObject sub70;
    char pad1[0x23c - 0x74];
    unsigned char unk23C;
    char pad2[0x42c - 0x23d];
    unsigned char unk42C;
};

class CGameObjectArray;

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;
    char pad1[0x158 - 0xd0];
    IGUISystem* guiSystem;

    int GetCreatureById(unsigned int id);
    int GetPlaceableById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    char pad0[0xcc];
    int cursorObject;

    void UpdateHoverObject();
    void SetHoverObject(int param_1);
};

// FUNCTION: 0x0070D170
void GameModeExplore::UpdateHoverObject()
{
    if (g_selectedTarget != -1) return;
    CPlaceable* pl;
    CCCreature* creature = (CCCreature*)g_clientExoApp->GetCreatureById(cursorObject);
    int id = cursorObject;
    CClientExoApp* app = g_clientExoApp;
    pl = (CPlaceable*)app->GetPlaceableById(id);
    if (!creature || (app = g_clientExoApp)->guiSystem->ReturnFalse_11C()) {
        if (pl && !g_clientExoApp->guiSystem->ReturnFalse_11C() && pl->unk23C && pl->sub70.IsActive() && pl->unk42C) {
            SetHoverObject(cursorObject);
            return;
        }
    } else {
        if (creature->unk23C && creature->sub70.IsActive() && (!creature->IsDead() || creature->HasLootableBodyBag())) {
            if (creature->IsDead() && creature->HasLootableBodyBag()) {
                SetHoverObject(creature->attr4.Get());
                return;
            }
            SetHoverObject(cursorObject);
            return;
        }
        SetHoverObject(-1);
        return;
    }
    SetHoverObject(-1);
}
