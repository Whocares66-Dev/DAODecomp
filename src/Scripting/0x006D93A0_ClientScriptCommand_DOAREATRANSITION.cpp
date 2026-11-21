#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

class CCModule {
public:
    unsigned char ForScript_DoAreaTransition(void* arrival);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

class __declspec(align(16)) ArrivalPoint {
public:
    char pad0[0x44];
    std::wstring areaTag;
    std::wstring waypointTag;
    int flags7C;
    char pad1[0x14];
    ArrivalPoint();
    ~ArrivalPoint();
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int DOAREATRANSITION(int commandId, int argumentCount);
private:
    int unk04[4];
    int unk14;
};

// FUNCTION: 0x006D93A0
int ClientScriptCommand::DOAREATRANSITION(int commandId, int argumentCount)
{
    std::wstring areaTag;
    std::wstring waypointTag;
    unsigned int result = 0;
    if (g_VirtualMachine->StackPopString(&areaTag) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&waypointTag) == 0)
        return -0x27f;
    ArrivalPoint arrival;
    arrival.areaTag = areaTag;
    arrival.waypointTag = waypointTag;
    arrival.flags7C = unk04[1];
    if (g_clientExoApp->GetModule() != 0)
        result = g_clientExoApp->GetModule()->ForScript_DoAreaTransition(&arrival);
    
    if (g_VirtualMachine->StackPushInteger(result) == 0)
        return -0x27e;
    return 0;
}


