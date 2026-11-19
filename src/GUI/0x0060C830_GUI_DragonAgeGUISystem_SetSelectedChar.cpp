// Candidate for 0x0060C830 GUI::DragonAgeGUISystem::SetSelectedChar.

namespace SmartData {
class Attribute {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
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
    virtual void SetCreatureId(unsigned int id);
    void* Get();
};
}

class CCCreatureStats {
public:
    void UpdateQuickbarUsable();
    void RebuildQuickbar();
    void RefreshCreatureAttributes();
};

class CCreature {
public:
    int pad0[0x1f1];
    SmartData::Attribute stats;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(void* id);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void* GetClassInfo();
    int pad0[0x56];
    SmartData::Attribute selectedChar;
    void SetSelectedChar(unsigned int creatureId);
};
}

// FUNCTION: 0x0060C830
void GUI::DragonAgeGUISystem::SetSelectedChar(unsigned int creatureId)
{
    selectedChar.SetCreatureId(creatureId);
    void* id = selectedChar.Get();
    CCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0) {
        CCCreatureStats* stats = (CCCreatureStats*)c->stats.Get();
        if (stats != 0) {
            stats->UpdateQuickbarUsable();
            stats->RebuildQuickbar();
            stats->RefreshCreatureAttributes();
        }
    }
}
