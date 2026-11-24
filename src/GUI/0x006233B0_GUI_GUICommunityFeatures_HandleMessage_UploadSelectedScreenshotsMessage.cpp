// Keep ECString's VC8 string alias distinct from the request header's ABI declaration.
#define wstring NativeWString
#include "ECMemory/StringAllocator.h"
#include <string>
// This unit calls the engine's out-of-line pool-string destructor.
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::~basic_string();
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
#undef wstring
#include "LockerUploadRequest.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <PopupData.h>

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0; T* first; T* last; T* end;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(((int)last-(int)first)>>2); }
    __forceinline T& checked(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return checked(i);
        return s_default;
    }
};
}
namespace std {
template<> vector<unsigned>::size_type vector<unsigned>::size() const;
}
namespace SmartData {
template<class T> class NoMemberLookup;
template<class T> class IndexedPointerMemberLookup;
template<class T> class InternalStorage; class ObserverNotification;
template<class T, template<class> class L, template<class> class S, class N> class Attribute {
public:
    int pad0[4];
    T* Get();
};
}
class LockerManager {
public:
    int pad0[0x293c/4]; int field293c; int field2940;
};
class OnlineFeatures {
public:
    char pad0[0xdd]; bool flagDD; unsigned char flagDE;
    char pad1[0x6d18-0xdf]; LockerManager* lockerManager;
    void SendOnlineTelemetry(unsigned a, unsigned b, const ECBase::PoolString* s, int c);
    int QueueLockerUpload(LockerUploadRequest req);
};
class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};
namespace GUI {
class DragonAgeGUISystem { public: bool ShowPopup(void* data); };
class GUIScreenshotInfo {
public:
    int pad0[0x58/4];
    SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr58;
    int pad68[(0xa8-0x68)/4];
    SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrA8;
    int padB8[(0x1b8-0xb8)/4];
    struct Selected { int pad0[4]; char Get(); } attr1b8;
    int pad1c8[(0x1e8-0x1c8)/4]; int field1e8;
};
class GUICommunityFeatures {
public:
    int pad0[0x128/4];
    SmartData::Attribute<ECBase::ECDynArray<GUIScreenshotInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr128;
    int UploadCategoryOf(int type);
    bool HandleMessage_UploadSelectedScreenshotsMessage(void* message);
};
}
class ClientExoApp { public: int pad0[0x158/4]; GUI::DragonAgeGUISystem* guiSystem; };
extern ClientExoApp* g_clientExoApp;

__forceinline void ShowUploadPopup(unsigned id) {
    PopupData popup;
    popup.first.SetStringId(id);
    *(unsigned char*)&popup.pad138 = 0;
    popup.locs28[0].SetStringId(0x4f76b);
    ((ECBase::ECString&)popup.slots[0]).Assign(L"GUI.DialogBoxClosed");
    GUI::DragonAgeGUISystem* sys = g_clientExoApp->guiSystem;
    if (sys) sys->ShowPopup(&popup);
}

// Same empty derived destructor as Core/ECString.cpp; expose its base cleanup here.
__forceinline ECBase::ECString::~ECString() {}

// Keep the real string in aligned storage so VC8 retains the original local order.
// Its copy constructor constructs Left's return value directly in this storage.
class TelemetryTag {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
public:
    __forceinline TelemetryTag(ECBase::ECString& source) {
        ((ECBase::ECString*)storage)->ECBase::ECString::ECString(source.Left(15));
    }
    __forceinline ~TelemetryTag() {
        ((ECBase::ECString*)storage)->ECBase::ECString::~ECString();
    }
    __forceinline const ECBase::PoolString* Get() const {
        return static_cast<const ECBase::PoolString*>((const ECBase::ECString*)storage);
    }
};

#pragma strict_gs_check(on)
// FUNCTION: 0x006233B0
bool GUI::GUICommunityFeatures::HandleMessage_UploadSelectedScreenshotsMessage(void* message)
{
    bool allowed = EclipseGame::Get()->GetOnlineFeatures()->flagDD;
    _ReadWriteBarrier();
    if (!allowed) {
        ShowUploadPopup(0x5cf9d);
        return false;
    } else {
    LockerUploadRequest req;
    std::vector<unsigned>* v = (std::vector<unsigned>*)attr128.Get();
    if (EclipseGame::Get()) {
        LockerManager* lm = EclipseGame::Get()->GetOnlineFeatures()->lockerManager;
        if (lm) {
            if (EclipseGame::Get()->GetOnlineFeatures()->flagDE == 1) {
                int count = 0;
                unsigned i = 0;
                if (v->size() > 0) {
                    do {
                        GUI::GUIScreenshotInfo* info = (*(ECBase::ECDynArray<GUI::GUIScreenshotInfo*>*)v)[i];
                        if (info && info->attr1b8.Get() == 1) count = count+1;
                        i = i+1;
                    } while (i < v->size());
                }
                if (lm->field2940+count > lm->field293c) {
                    ShowUploadPopup(0x5b69e);
                    return false;
                }
            }
        }
    }
    unsigned j = 0;
    if (v->size() > 0) {
        do {
            GUI::GUIScreenshotInfo* info = (*(ECBase::ECDynArray<GUI::GUIScreenshotInfo*>*)v)[j];
            if (info && info->attr1b8.Get() == 1) {
                (ECBase::ECString&)req.name8 = *info->attr58.Get();
                req.unk60 = UploadCategoryOf(info->field1e8);
                (ECBase::ECString&)req.name40 = *info->attrA8.Get();
                req.unk64 = true;
                if (EclipseGame::Get()) {
                    TelemetryTag tag((ECBase::ECString&)req.name8);
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45,0x50534352,tag.Get(),0);
                    EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req);
                }
            }
            j = j+1;
        } while (j < v->size());
    }
    return true;
    }
}
