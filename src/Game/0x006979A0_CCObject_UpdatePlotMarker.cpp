#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"

// Retain the verified string layout and this caller's out-of-line lifetime routines.
class StringTemporary {
    unsigned storage[sizeof(std::wstring) / sizeof(unsigned)];
    void FUN_004C2480(const wchar_t* text);
    void FUN_004C0DB0();
public:
    __forceinline StringTemporary(const wchar_t* text) { FUN_004C2480(text); }
    __forceinline ~StringTemporary() { FUN_004C0DB0(); }
};

#pragma strict_gs_check(on)


namespace GUI {
class GUIFloatyLayer {
public:
    void ShowFloatyIcon(void* object, void* icon);
};
}

class FloatyLayer {
public:
    static GUI::GUIFloatyLayer* Get();
};

class CCParty {
public:
    int IsInParty(unsigned int id);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

class CClientOptions {
public:
    char pad0[0xA8];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

extern CClientExoApp* g_clientExoApp;
extern CClientOptions* g_ClientOptions;

class CCObject {
public:
    char pad0[4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
    char pad1[0x1ac - 0x14];
    unsigned char visible;
    char pad2[0x259 - 0x1ad];
    unsigned char isPlotDestination;
    unsigned char isPlotGiver;
    void UpdatePlotMarker();
};

// FUNCTION: 0x006979A0
void CCObject::UpdatePlotMarker()
{
    StringTemporary icon(L"");
    if (visible != 0 && g_ClientOptions != 0) {
        if (g_ClientOptions->attr.Get() != 0) {
            CCParty* party = g_clientExoApp->GetParty();
            if (party != 0) {
                unsigned int id = attr4.Get();
                if (party->IsInParty(id) == 0) {
                    if (isPlotDestination != 0) {
                        ((ECBase::ECString*)&icon)->Assign(L"PlotDestination");
                    } else {
                        if (isPlotGiver == 0) goto done;
                        ((ECBase::ECString*)&icon)->Assign(L"PlotGiver");
                    }
                }
            }
        }
    }
done:
    FloatyLayer::Get()->ShowFloatyIcon(this, &icon);
}
