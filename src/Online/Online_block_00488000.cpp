#include "ECBase/ECString.h"
#include <map>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "HttpManager.h"  // verified class header (tools/adopt.py)
#include <PopupData.h>
#include "ListWithDefault.h"

namespace Online {
class TextTable {
public:
    std::map<unsigned int, ECBase::ECString> entries;
    unsigned int unk0C;
    ECBase::ECString text;
    TextTable(ECBase::ECString s);
};
}

class CCModule;

namespace GUI {
class DragonAgeGUISystem {
public:
    bool ShowPopup(void* popupData);
};
}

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
    virtual void vf54(int v);
    bool GetByte_0xC();
};

class CClientOptions {
public:
    char pad0[0x320];
    Stub stub320;
    void SaveToDragonAgeIni();
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
};

class OfferManager {
public:
    void ProcessResponses(void* responses);
};

class DADM {
public:
    void HandleOfferResponses(ECBase::ECDynArray<OnlineRec24>* responses);
};

extern CClientOptions* g_ClientOptions;
extern CClientExoApp* g_clientExoApp;

class OnlineFeatures {
public:
    void ProcessHttpResponses();
    void UnlockPendingErfSources();
    __forceinline void SetResponseFlag(int value) { unkEC = value; }
private:
    char pad0[0xdc];
    unsigned char unkDC;
    char pad1[0xec - 0xdd];
    unsigned char unkEC;
    char pad2[0x6d1c - 0xed];
    OfferManager* offerMgr;
    char pad3[0x6d28 - 0x6d20];
    HttpManager* httpManager;
    DADM dadm;
};

class IniFile {
public:
    IniFile();
    void Clear();
    ~IniFile();
    ECBase::ECString unk0;
    ListWithDefault unk1C;
};

// From src/Online/0x00488930_Online_TextTable_TextTable_name.cpp
// FUNCTION: 0x00488930
Online::TextTable::TextTable(ECBase::ECString s)
{
    text = s;
}

// From src/Online/0x00488CF0_OnlineFeatures_ProcessHttpResponses.cpp
// FUNCTION: 0x00488CF0
void OnlineFeatures::ProcessHttpResponses()
{
    HttpManager* manager = httpManager;
    if (manager != 0) {
        ECBase::ECDynArray<OnlineRec24>* responses = &manager->records;
        if (responses == 0) return;
        int n = responses->size();
        int idx = n - 1;
        if (idx >= 0) {
            do {
                OnlineRec24* response = (OnlineRec24*)responses->GetOrDefault(idx);
                if (response->id == 0x1a) {
                    if (response->status == 200) {
                        ECBase::ECString* sb = (ECBase::ECString*)&response->payload;
                        long result = sb->WideToLongSigned();
                        if (result == 0) {
                            unsigned char connected = unkDC;
                            SetResponseFlag(connected ? 0 : result == 0);
                            Stub* opt = &g_ClientOptions->stub320;
                            unsigned char shownBefore = opt->GetByte_0xC();
                            if (shownBefore == 0) {
                                opt->vf54(1);
                                g_ClientOptions->SaveToDragonAgeIni();
                                GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
                                if (gui != 0) {
                                    PopupData pop;
                                    pop.first.SetStringId(0x71df0);
                                    *(unsigned char*)&pop.pad138 = false;
                                    pop.locs28[0].SetStringId(0x4f76b);
                                    ((ECBase::ECString*)&pop.slots[0])->Assign(L"GUI.DialogBoxClosed");
                                    gui->ShowPopup(&pop);
                                }
                            }
                        }
                    } else {
                        SetResponseFlag(unkDC ? false : response->status != 200);
                    }
                    responses->RemoveAt(idx);
                }
                idx = idx - 1;
            } while (idx >= 0);
        }
        dadm.HandleOfferResponses(responses);
        int countBefore = responses->size();
        offerMgr->ProcessResponses(responses);
        int countAfter = responses->size();
        if (countBefore != countAfter && g_clientExoApp->GetModule() == 0) {
            UnlockPendingErfSources();
        }
        // Preserve the count-based traversal performed before clearing responses.
        unsigned int responseIndex = 0;
        unsigned int responseCount = responses->GetCount();
        if (responseCount > 0) {
            do {
                responseIndex = responseIndex + 1;
                responseCount = responses->GetCount();
            } while (responseIndex < responseCount);
        }
        responses->Clear(0);
    }
}

// From src/Online/0x0048A970_IniFile_IniFile.cpp
// FUNCTION: 0x0048A970
IniFile::IniFile()
    : unk1C(ListDefault())
{
}
