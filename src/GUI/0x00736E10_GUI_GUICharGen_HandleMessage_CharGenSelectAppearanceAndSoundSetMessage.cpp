#include "SmartData/Attribute.h"
#include <windows.h>



class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk4;
};

class AIMaster {
public:
    void DeliverNow(void* a, void* b, int c, void* d);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetObject(int index, void* value);
    void SetString(int index, void* value);
    int pad[7];
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int unk20;
    void* unk24;
    char pad[0x50 - 0x28];
};

namespace GUI {
// keeps its own GUIPaperdoll: C2039 'SavePortraitSettingsToPlayerChar' : is not a member of 'GUI::GUIPaperdoll'
class GUIPaperdoll {
public:
    void SavePortraitSettingsToPlayerChar();
    void CommitHeadMorph();
};

class GUICharGen {
public:
    char pad0[0x110];
    GUIPaperdoll* paperdoll110;
    bool HandleMessage_CharGenSelectAppearanceAndSoundSetMessage(int* msg);
};
}

// FUNCTION: 0x00736E10
bool GUI::GUICharGen::HandleMessage_CharGenSelectAppearanceAndSoundSetMessage(int* msg)
{
    void* attr = (void*)0xffffffff;
    if (g_clientExoApp->GetModule() != 0) {
        CCModule* m = g_clientExoApp->GetModule();
        attr = m->unk4.Get();
    }
    CScriptEvent* ev = new CScriptEvent();
    ev->unk24 = attr;
    ev->SetObject(0, (void*)msg[1]);
    ev->unk20 = 0x30;
    ev->SetString(0, (void*)(msg + 3));
    g_clientExoApp->aiMaster->DeliverNow(attr, attr, 10, ev);
    if (paperdoll110 != 0) {
        paperdoll110->SavePortraitSettingsToPlayerChar();
        paperdoll110->CommitHeadMorph();
    }
    return true;
}
