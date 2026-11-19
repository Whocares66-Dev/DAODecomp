#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    int pad[7];
    bool operator==(unsigned short* text);
};
}

class LocString {
public:
    void SetText(const wchar_t* text);
};

class Stub {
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
    void* GetAddress_0xC();
};

class CExoObject {
public:
    int pad0[0xb8 / 4];
    ECBase::ECString str;
    Stub stub;
};

class CCParty {
public:
    int pad0[0x48c / 4];
    std::wstring dogName;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopString(std::wstring* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETNAME(int, int);
};

// FUNCTION: 0x0066BA00
int ScriptCommand::SETNAME(int, int)
{
    int id = -1;
    std::wstring text;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&text) == 0)
        return -639;
    CExoObject* obj = (CExoObject*)g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        if (obj->str.operator==((unsigned short*)L"gen00fl_dog")) {
            CCParty* party = g_clientExoApp->GetParty();
            if (party != 0)
                party->dogName = text;
        }
        Stub* s = &obj->stub;
        ((LocString*)s->GetAddress_0xC())->SetText((wchar_t*)&text);
        s->vf24();
    }
    return 0;
}
