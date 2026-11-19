#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
};

extern CVirtualMachine* g_VirtualMachine;

class GUISystem {
public:
    virtual void vslot00(); virtual void vslot04(); virtual void vslot08(); virtual void vslot0C();
    virtual void vslot10(); virtual void vslot14(); virtual void vslot18(); virtual void vslot1C();
    virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vslot2C();
    virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vslot3C();
    virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vslot4C();
    virtual void vslot50(); virtual void vslot54(); virtual void vslot58(); virtual void vslot5C();
    virtual void vslot60(); virtual void vslot64(); virtual void vslot68(); virtual void vslot6C();
    virtual void vslot70(); virtual void vslot74(); virtual void vslot78(); virtual void vslot7C();
    virtual void vslot80(); virtual void vslot84(); virtual void vslot88(); virtual void vslot8C();
    virtual void vslot90(); virtual void vslot94(); virtual void vslot98(); virtual void vslot9C();
    virtual void vslotA0(); virtual void vslotA4(); virtual void vslotA8(); virtual void vslotAC();
    virtual void vslotB0(); virtual void vslotB4(); virtual void vslotB8(); virtual void vslotBC();
    virtual void vslotC0(); virtual void vslotC4(); virtual void vslotC8(); virtual void vslotCC();
    virtual void vslotD0(); virtual void vslotD4(); virtual void vslotD8(); virtual void vslotDC();
    virtual void vslotE0(); virtual void vslotE4(); virtual void vslotE8(); virtual void vslotEC();
    virtual void vslotF0(); virtual void vslotF4(); virtual void vslotF8(); virtual void vslotFC();
    virtual void vslot100(); virtual void vslot104(); virtual void vslot108(); virtual void vslot10C();
    virtual void vslot110(); virtual void vslot114(); virtual void vslot118(); virtual void vslot11C();
    virtual void vslot120(); virtual void vslot124(); virtual void vslot128(); virtual void vslot12C();
    virtual void vslot130(); virtual void vslot134(); virtual void vslot138(std::wstring* s);
};

class CClientExoApp {
public:
    int pad[0x56];
    GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GUIPRINTHIERARCHY(int commandId, int argumentCount);
};

// FUNCTION: 0x006D5ED0
int ClientScriptCommand::GUIPRINTHIERARCHY(int commandId, int argumentCount)
{
    std::wstring s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -0x27f;
    GUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0)
        gui->vslot138(&s);
    return 0;
}
