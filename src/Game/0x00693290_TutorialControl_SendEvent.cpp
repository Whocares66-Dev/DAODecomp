#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CDataArrays {
public:
    char pad[0x20];
    void SetInteger(int index, int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    char pad1[0x50 - 0x24];
};

class CCObject {
public:
    void DeliverEventScript(CScriptEvent** ev, std::wstring* name);
};

class CClientExoApp {
public:
    void* GetControlledCreature();
};

extern CClientExoApp* g_clientExoApp;

class TutorialControl {
public:
    char pad0[0x88];
    int i88;
    int unk8C[4];
    int i9c;
    int ia0;
    void SendEvent(int type, CScriptEvent* ev);
};

// FUNCTION: 0x00693290
void TutorialControl::SendEvent(int type, CScriptEvent* ev)
{
    if (ev == 0 || (int)ev == ia0) {
        if (i88 != 0 && i9c == type) {
            CCObject* creature = (CCObject*)g_clientExoApp->GetControlledCreature();
            if (creature != 0) {
                ev = new CScriptEvent();
                ev->type = type;
                ev->SetInteger(0, i88);
                std::wstring name(L"genev_tutorial");
                creature->DeliverEventScript(&ev, &name);
            }
        }
    }
}
