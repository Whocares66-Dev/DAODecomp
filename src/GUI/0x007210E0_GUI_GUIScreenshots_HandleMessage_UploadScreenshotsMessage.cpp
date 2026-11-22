extern "C" void __cdecl _invalid_parameter_noinfo();
#define STDWSTRING_H
// The verified header lacks this constructor declaration. Extend only its
// seven-word padding declaration, preserving the verified object layout.
#define pad0 pad0[7]; wstring(const wchar_t* s); typedef int HeaderPaddingExtent
#include "LockerUploadRequest.h"
#undef pad0
#include "PopupData.h"

namespace SmartData {
class NoMemberLookup; class IndexedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N> class Attribute;
}
namespace ECBase {
class ECString {
public:
    ECString(const wchar_t*);
    ~ECString();
    ECString* Assign(const wchar_t*);
    int pad[7];
};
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
            req.name8 = *(std::wstring*)a->At(i)->GetAddress_0xC();
            req.unk5C = 0xce9;
            req.unk60 = 0;
            StrArray* b = listB.GetAddress_0xC();
            req.name40 = *(std::wstring*)b->At(i)->GetAddress_0xC();
            {
                std::wstring name(L"SCREENSHOTS");
                req.name24 = *(const std::wstring*)((ECFileAccess::Aliases*)ECFileAccess::Aliases::Get())->Find(&name);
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
