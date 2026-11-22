#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
 // HttpManager's header owns legacy container and string layout declarations.
#define std HttpManagerStd
#define ECString HttpManagerECString
#include "HttpManager.h"
#undef ECString
#undef std  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
#define STDWSTRING_GS_BUFFER
#define wstring PopupWideString
#include <PopupData.h>
#undef wstring

class String {
public:
    int unk0[7];
    long WideToLongSigned();
};

namespace ECBase {
struct OnlineRec24 {
    int id;
    int status;
    String payload;
};

template<>
class ECDynArray<OnlineRec24> {
    typedef OnlineRec24 T;
public:
    int unk0;
    T* begin;
    T* end;
    static T s_default;
    __forceinline unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    __forceinline T* At(unsigned int i) { if (i < size()) return &(*this)[i]; return &s_default; }
    __forceinline T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return begin[i]; }
    unsigned int GetCount();
    void RemoveAt(unsigned int index);
    void Clear(bool freeMemory);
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
    void HandleOfferResponses(ECBase::ECDynArray<ECBase::OnlineRec24>* responses);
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

// FUNCTION: 0x00488CF0
void OnlineFeatures::ProcessHttpResponses()
{
    HttpManager* manager = httpManager;
    if (manager != 0) {
        ECBase::ECDynArray<ECBase::OnlineRec24>* responses = (ECBase::ECDynArray<ECBase::OnlineRec24>*)&manager->records;
        if (responses == 0) return;
        int n; if (responses->begin == 0) n = 0; else n = responses->end - responses->begin;
        int idx = n - 1;
        if (idx >= 0) {
            do {
                ECBase::OnlineRec24* response = responses->At(idx);
                if (response->id == 0x1a) {
                    if (response->status == 200) {
                        String* sb = &response->payload;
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
        int countBefore; if (responses->begin == 0) countBefore = 0; else countBefore = responses->end - responses->begin;
        offerMgr->ProcessResponses(responses);
        int countAfter; if (responses->begin == 0) countAfter = 0; else countAfter = responses->end - responses->begin;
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




