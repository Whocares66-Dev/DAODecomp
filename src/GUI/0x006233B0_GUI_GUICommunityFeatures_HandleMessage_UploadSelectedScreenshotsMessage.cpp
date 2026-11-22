#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class LockerUploadRequest {
public:
    LockerUploadRequest();
    LockerUploadRequest(const LockerUploadRequest& other);
    LockerUploadRequest& operator=(const LockerUploadRequest& other);
    ~LockerUploadRequest();
    int unk0;  // +0x0 own, 9 files [type?]; also: int unk0 (used, 2 files), int[26] data (used, 1 files), ? d (used, 4 files)
    int unk4;  // +0x4 own, 6 files; also: int unk0, unk4 (used, 2 files), ? unk4 (used, 3 files)
    std::wstring name8;  // +0x8 own, 5 files; also: ECBase::ECString name8 (used, 1 files), std::wstring f08 (used, 1 files), ? name8 (used, 4 files)
    std::wstring name24;  // +0x24 own, 4 files; also: int[7] unk24 (used, 1 files), ? name24 (used, 5 files)
    std::wstring name40;  // +0x40 own, 4 files; also: std::wstring name8, name24, name40 (used, 4 files), std::wstring f40 (used, 1 files), ECBase::ECString name24, name40 (used, 1 files)
    int unk5C;  // +0x5C own, 4 files; also: int unk5c (used, 1 files), ? unk5C (used, 5 files)
    int unk60;  // +0x60 own, 5 files; also: int unk5C, unk60 (used, 5 files)
    unsigned char unk64;  // +0x64 own, 4 files; also: bool[4] flags (used, 1 files), unsigned char[4] flags (used, 1 files), ? unk64 (used, 4 files)
    unsigned char unk65;  // +0x65 own, 4 files; also: ? unk65 (used, 4 files)
    unsigned char unk66;  // +0x66 own, 4 files; also: unsigned char unk64, unk65, unk66 (used, 4 files)
};


#define STDWSTRING_H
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
// An empty allocator keeps the VC2005 wide string layout while exposing the
// primary template's out-of-line copy assignment, absent from ECString's specialization.
struct UploadStringAllocator : std::allocator<wchar_t> {};
typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, UploadStringAllocator> UploadString;
typedef char UploadStringLayout[sizeof(UploadString) == sizeof(std::wstring) ? 1 : -1];
namespace std {
template<> UploadString& UploadString::operator=(const UploadString&);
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
    void SendOnlineTelemetry(unsigned a, unsigned b, const std::wstring* s, int c);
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
    SmartData::Attribute<std::wstring,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr58;
    int pad68[(0xa8-0x68)/4];
    SmartData::Attribute<std::wstring,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrA8;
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
                ((UploadString&)req.name8) = (const UploadString&)*info->attr58.Get();
                req.unk60 = UploadCategoryOf(info->field1e8);
                ((UploadString&)req.name40) = (const UploadString&)*info->attrA8.Get();
                req.unk64 = true;
                if (EclipseGame::Get()) {
                    ECBase::ECString tag = ((ECBase::ECString&)req.name8).Left(15);
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45,0x50534352,&tag,0);
                    EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req);
                }
            }
            j = j+1;
        } while (j < v->size());
    }
    return true;
    }
}
