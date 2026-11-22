class FilteredGroupedItemView {
public:
    void SetCreatureId(unsigned int creatureId);
};

class Stub {
public:
    FilteredGroupedItemView** GetAddress_0xC();
};

__declspec(noinline) FilteredGroupedItemView** Stub::GetAddress_0xC() { return (FilteredGroupedItemView**)((char*)this + 0xC); }

namespace SmartData {
class Attribute {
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
    int pad[3];
    int Get();
};

class SmartObject {
public:
};
}

namespace GUI {
class GUISystem {
public:
    char pad0[0x15c];
    SmartData::Attribute attr15C;
};

class GUIPaperdoll {
public:
    void UpdateCharacterPortrait();
};

class GUIScene : public SmartData::SmartObject {
public:
};

class GUIInventory : public GUI::GUIScene {
public:
    static bool s_portraitRefreshEnabled;
    int pad0[0x30];
    GUIPaperdoll* paperdoll;
    int pad1[0x4d];
    unsigned char flag1F8;
    char pad2[3];
    SmartData::Attribute attr1FC;
    bool HandleMessage_SelectedGUICharacterChangedMessage(void* msg);
};
}

class PortraitRenderer {
public:
    void SavePortraitImage(const wchar_t* path);
};

class CCCreature {
public:
    int pad0;
    SmartData::Attribute attr4;
    int pad1[(0x78c - 0x14) / 4];
    PortraitRenderer* portraitRenderer;
};

class CCParty {
public:
    char pad0[0x4aa];
    unsigned char unk4AA;
    unsigned int GetHero();
};

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::GUISystem* guiSystem;

    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
    CCCreature* GetHeroCreature() { return GetCreatureById(GetParty()->GetHero()); }
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x007319E0
bool GUI::GUIInventory::HandleMessage_SelectedGUICharacterChangedMessage(void* msg)
{
    SmartData::Attribute* a = &attr1FC;
    if (a->Get() != 0) {
        GUI::GUISystem* guiSystem = g_clientExoApp->guiSystem;
        if (g_clientExoApp->GetParty() != 0) {
            CCCreature* creature = g_clientExoApp->GetHeroCreature();
            if (paperdoll != 0 && flag1F8 != 0 && g_clientExoApp->GetParty()->unk4AA != 0 && s_portraitRefreshEnabled) {
                paperdoll->UpdateCharacterPortrait();
                if (creature != 0 && creature->portraitRenderer != 0) {
                    creature->portraitRenderer->SavePortraitImage(0);
                }
                g_clientExoApp->GetParty()->unk4AA = 0;
            }
            flag1F8 = 0;
            if (guiSystem != 0 && creature != 0) {
                if (creature->attr4.Get() == guiSystem->attr15C.Get()) {
                    flag1F8 = 1;
                }
            }
        }
        if (guiSystem != 0) {
            (*((Stub*)a)->GetAddress_0xC())->SetCreatureId(guiSystem->attr15C.Get());
            a->vf9();
        }
    }
    return true;
}
