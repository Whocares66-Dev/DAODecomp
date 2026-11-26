#include "ECBase/ECString.h"
// Candidate for 0x0051B840 GuiFSCommand::HideGuiScene. Check: python tools/daocheck.py <this file>



class GuiSystem {
public:
    virtual void unkSlot00();
    virtual void unkSlot01();
    virtual void unkSlot02();
    virtual void unkSlot03();
    virtual void unkSlot04();
    virtual void unkSlot05();
    virtual void unkSlot06();
    virtual void unkSlot07();
    virtual void unkSlot08();
    virtual void unkSlot09();
    virtual void unkSlot0A();
    virtual void unkSlot0B();
    virtual void unkSlot0C();
    virtual void unkSlot0D();
    virtual void unkSlot0E();
    virtual void unkSlot0F();
    virtual void unkSlot10();
    virtual void unkSlot11();
    virtual void HideScene(const ECBase::ECString& name);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class GuiFSCommand {
public:
    static void HideGuiScene(int unused, const char* name);
};

// FUNCTION: 0x0051B840
void GuiFSCommand::HideGuiScene(int unused, const char* name)
{
    ECBase::ECString label(name);
    g_clientExoApp->guiSystem->HideScene(label);
}
