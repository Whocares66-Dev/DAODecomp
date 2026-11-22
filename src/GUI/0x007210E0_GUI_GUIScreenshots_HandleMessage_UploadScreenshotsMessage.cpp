#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
#define STDWSTRING_H
// Out-of-line string ABI used by this caller; inherit the verified string layout.
namespace StringCalls {
class basic_string : public std::wstring {
public:
    basic_string(const wchar_t*);
    ~basic_string();
    basic_string& operator=(const std::wstring&);
};
}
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


#include "PopupData.h"

namespace SmartData {
class NoMemberLookup; class IndexedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N> class Attribute;
}
namespace ECBase {
template<class T> class ECDynArray {
public:
 int unk0; T* first; T* last; T* end;
 static T s_default;
 __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T* At(unsigned i) { if (i < size()) return &(*this)[i]; return &s_default; }
};
}
namespace SmartData {
template<class T, class L, class S, class N> class Attribute { public: int pad[10]; void* GetAddress_0xC(); };
template<> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> { public: int pad[4]; unsigned char GetByte_0xC(); };
template<class T> class Attribute<ECBase::ECDynArray<T>, IndexedMemberLookup, InternalStorage, ObserverNotification> {
public: int pad[7]; ECBase::ECDynArray<T>* GetAddress_0xC();
};
}
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> StrAttr;
typedef SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> BoolAttr;
typedef ECBase::ECDynArray<StrAttr> StrArray;
typedef ECBase::ECDynArray<BoolAttr> BoolArray;
typedef SmartData::Attribute<StrArray,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> StrList;
typedef SmartData::Attribute<BoolArray,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> BoolList;
class OnlineFeatures { public: int QueueLockerUpload(LockerUploadRequest); };
class EclipseGame { public: static EclipseGame* Get(); OnlineFeatures* GetOnlineFeatures(); };
namespace ECFileAccess { class Aliases { public: static unsigned Get(); const void* Find(const void*); }; }
namespace GUI { class DragonAgeGUISystem { public: bool ShowPopup(void*); }; }
class CClientExoApp { public: int pad[0x158/4]; GUI::DragonAgeGUISystem* guiSystem; };
extern CClientExoApp* g_clientExoApp;
class UploadScreenshotsMessage;
class PopupDataLocal : public PopupData { public: char buffer[0]; };
namespace GUI {
class GUIScreenshots {
public:
    int pad0[0xc0/4];
    StrList listA; StrList listB; BoolList listC;
    void SaveChangedDescriptions();
    bool HandleMessage_UploadScreenshotsMessage(const UploadScreenshotsMessage&);
};
}
// FUNCTION: 0x007210E0
bool GUI::GUIScreenshots::HandleMessage_UploadScreenshotsMessage(const UploadScreenshotsMessage& m)
{
    SaveChangedDescriptions();
    LockerUploadRequest req;
    unsigned i = 0;
    StrArray* a = listA.GetAddress_0xC();
    for (; i < a->size(); ++i) {
        BoolArray* f = listC.GetAddress_0xC();
        if (f->At(i)->GetByte_0xC() == 1) {
            ((StringCalls::basic_string&)req.name8) = *(std::wstring*)a->At(i)->GetAddress_0xC();
            req.unk5C = 0xce9;
            req.unk60 = 0;
            StrArray* b = listB.GetAddress_0xC();
            ((StringCalls::basic_string&)req.name40) = *(std::wstring*)b->At(i)->GetAddress_0xC();
            {
                StringCalls::basic_string name(L"SCREENSHOTS");
                ((StringCalls::basic_string&)req.name24) = *(const std::wstring*)((ECFileAccess::Aliases*)ECFileAccess::Aliases::Get())->Find(&name);
            }
            if (EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req) < 0) {
                PopupDataLocal popup;
                popup.first.SetStringId(0x5cf9d);
                *(unsigned char*)&popup.pad138 = 0;
                popup.locs28[0].SetStringId(0x4f76b);
                ((ECBase::ECString*)&popup.slots[0])->Assign(L"GUIScreenshots.GUIDialogResult");
                GUI::DragonAgeGUISystem* gs = g_clientExoApp->guiSystem;
                if (gs) gs->ShowPopup(&popup);
            }
        }
    }
    return true;
}
