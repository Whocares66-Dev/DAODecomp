#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x004AB470 ContentManager::RefreshPurchaseState.

extern ECBase::ECString g_emptyString;
extern ECBase::ECString DAT_00C2B26C;

namespace ECBase {
template <class T>
class ECDynArray : public std::vector<T> {
public:
    using std::vector<T>::_Myfirst;
    using std::vector<T>::_Mylast;
    static T s_default;
    unsigned int GetCount();
    T* At(unsigned int index);
    __forceinline unsigned int count_inline() const { return this->_Myfirst == 0 ? 0 : (unsigned int)(this->_Mylast - this->_Myfirst); }
    __forceinline T& checked(unsigned int i) { if (!(i < count_inline())) _invalid_parameter_noinfo(); return this->_Myfirst[i]; }
    __forceinline T* elem(unsigned int i, T* d) { if (i < count_inline()) return &checked(i); return d; }
};

// This array stores each 0x1c-byte string in a 0x20-byte entry.
struct ECStringArrayEntry {
    ECString value;
    unsigned int reserved;
};
template <>
class ECDynArray<ECString> : public std::vector<ECStringArrayEntry> {
public:
    __forceinline unsigned int count_inline() const { return this->_Myfirst == 0 ? 0 : (unsigned int)(this->_Mylast - this->_Myfirst); }
    __forceinline ECString& checked(unsigned int i) { if (!(i < count_inline())) _invalid_parameter_noinfo(); return this->_Myfirst[i].value; }
    __forceinline ECString* elem(unsigned int i, ECString* d) { if (i < count_inline()) return &checked(i); return d; }
};

class AddInItem {
public:
    char pad0[0x38];
    ECString name;
    char pad1[0x1c0 - 0x54];
    ECDynArray<ECString> strs;
};
}

class Offer {
public:
    ECBase::ECString id;
    char pad[0x174 - 0x1c];
};

namespace SmartData {
struct NoMemberLookup {};
template<class T> struct IndexedPointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class Lookup, class Storage, class Notification>
class Attribute {
public:
    T* GetAddress_0xC();
    virtual void FindMember();
    virtual ~Attribute();
    virtual void HasMember();
    virtual void AddMember();
    virtual void RemoveMember();
    virtual void SetMemberName();
    virtual void GetMemberId();
    virtual void GetMemberName();
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText();
    virtual void GetTextInto();
    virtual void GetText();
    virtual void GetNumber();
    virtual void GetTypeTag();
    virtual void SetFromAttribute();
    virtual void GetMemberCount();
    virtual void CreateMemberIterator();
    virtual void vf48();
    virtual void GetOwner();
    virtual void RefreshData();
    virtual void Set(T value);
};
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrStr;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;
class PRCDownloadingContent {
public:
    int pad0[0xe0/4];
    AttrStr field_0xE0;
    int pad1[(0x260-0xe4)/4];
    char unk260;
};
typedef SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup<PRCDownloadingContent*>, SmartData::InternalStorage, SmartData::ObserverNotification> AttrDownloading;

class OfferManager {
public:
    ECBase::ECDynArray<Offer>* GetOfferList();
    ECBase::ECDynArray<ECBase::AddInItem>* ReturnThis();
};

class OnlineFeatures {
public:
    char pad0[0x6d1c];
    OfferManager* offerMgr;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class ContentManager {
public:
    char pad0[0xa4];
    AttrDownloading field_0xA4;
    char pad1[0xdc - 0xa8];
    AttrStr field_0xDC;
    char pad2[0x17c - 0xe0];
    AttrBool field_0x17C;
    void MarkProgressDirty();
    bool FillDownloadingContentFromOffer(ECBase::ECString* contentId, PRCDownloadingContent* content);
    void RefreshPurchaseState();
};

template <class A, class T>
__forceinline T* ElemAt(A* a, unsigned int i, T* dflt)
{
    return a->elem(i, dflt);
}

// FUNCTION: 0x004AB470
void ContentManager::RefreshPurchaseState()
{
    field_0x17C.Set(0);
    ECBase::ECDynArray<PRCDownloadingContent*>* downloads = field_0xA4.GetAddress_0xC();
    int dlCount;
    if (downloads->_Myfirst == 0)
        dlCount = 0;
    else
        dlCount = (int)(downloads->_Mylast - downloads->_Myfirst);
    if (EclipseGame::Get() == 0)
        return;
    OfferManager* om = EclipseGame::Get()->GetOnlineFeatures()->offerMgr;
    if (om == 0) goto refresh_downloads;
    if (!(g_emptyString == (const wchar_t*)0)) goto refresh_downloads;
    {
        ECBase::ECDynArray<Offer>* offers = om->GetOfferList();
        ECBase::ECDynArray<ECBase::AddInItem>* addins = om->ReturnThis();
        if (offers != 0 && addins != 0) {
            int n = addins->GetCount();
            int osz = offers->size();
            int i = 0;
            if (n > 0) {
                ECBase::ECString* target = field_0xDC.GetAddress_0xC();
                do {
                    if (addins->At(i)->name == *target) {
                        bool all = true;
                        unsigned int j = 0;
                        while (j < ElemAt(addins, i, &ECBase::ECDynArray<ECBase::AddInItem>::s_default)->strs.count_inline()) {
                            bool found = false;
                            for (int k = 0; k < osz; k++) {
                                Offer* o = ElemAt(offers, k, &ECBase::ECDynArray<Offer>::s_default);
                                ECBase::AddInItem* a2 = ElemAt(addins, i, &ECBase::ECDynArray<ECBase::AddInItem>::s_default);
                                ECBase::ECString* s = ElemAt(&a2->strs, j, &DAT_00C2B26C);
                                if (*s == o->id) {
                                    found = true;
                                    break;
                                }
                            }
                            all = (all && found);
                            j++;
                        }
                        field_0x17C.Set(all);
                        break;
                    }
                    i++;
                } while (i < n);
            }
        }
    }
refresh_downloads:
    for (int d = 0; d < dlCount; d++) {
        PRCDownloadingContent** p1 = ElemAt(downloads, d, &ECBase::ECDynArray<PRCDownloadingContent*>::s_default);
        if ((*p1)->unk260 == 0) {
            PRCDownloadingContent** p2 = ElemAt(downloads, d, &ECBase::ECDynArray<PRCDownloadingContent*>::s_default);
            FillDownloadingContentFromOffer((*ElemAt(downloads, d, &ECBase::ECDynArray<PRCDownloadingContent*>::s_default))->field_0xE0.GetAddress_0xC(), *p2);
        }
    }
    MarkProgressDirty();
}
