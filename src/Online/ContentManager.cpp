#include "PCH/OnlinePCH.h"
#define DAO_DEFINE_ACHIEVEMENT_DEFAULT
#include <limits>
#include "EclipseGame.h"
#include "ContentManager.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "PRCDownloadingContent.h"
#include "PRCInstalledContent.h"
#include "PRCOffer.h"
#include "AddInItem.h"
#include "AddInRecord.h"
#include "AddInsManager.h"
#include "Offer.h"
#include "ECResMan/ResMan.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CreatureAbilities.h"
#include "Gff4/FlatFile.h"
#include "SaveLoadProxy.h"
#include "PopupData.h"
#include "GUI/DragonAgeGUISystem.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo ContentManager::s_classInfo = {-1, 0};

template <> void std::vector<unsigned int>::_Tidy() throw();

// Defined out of line in src/Core/ECDynArray.cpp (0x004AA9A0).
template <> const void *ECBase::ECDynArray<AddInItem>::At(unsigned int) const;

extern ECBase::ECString g_emptyString;

template <class T> static __forceinline T *ElemAt(ECBase::ECDynArray<T> *a, unsigned int i, T *dflt)
{
    if (i < a->InlineSize())
        return &a->CheckedAt(i);
    return dflt;
}

template <class T> static __forceinline T **DynAtOrDefault(ECBase::ECDynArray<T *> &arr, unsigned int i)
{
    return (i < arr.InlineSize()) ? (arr.RawFirst() + i) : &ECBase::ECDynArray<T *>::s_default;
}

static __forceinline ECBase::ECString *getSub(AddInItem *it, unsigned j)
{
    ECBase::ECDynArray<PRCItem> &entries = it->v1c0;
    if (j < entries.InlineSize())
    {
        if (!(j < entries.InlineSize()))
            _invalid_parameter_noinfo();
        return &entries.RawFirst()[j].name;
    }
    return &ECBase::ECDynArray<PRCItem>::s_default.name;
}

static __forceinline AddInItem *getOffer(ECBase::ECDynArray<AddInItem> *arr, unsigned i)
{
    if (i < arr->InlineSize())
        return &arr->ElementAt(i);
    return &ECBase::ECDynArray<AddInItem>::s_default;
}

static __forceinline AddInRecord *getRecord(ECBase::ECDynArray<AddInRecord> *mgr, unsigned i)
{
    if (i < mgr->InlineSize())
    {
        if (!(i < mgr->InlineSize()))
            _invalid_parameter_noinfo();
        return &mgr->RawFirst()[i];
    }
    return &ECBase::ECDynArray<AddInRecord>::s_default;
}

namespace Online
{
void __cdecl ParseReleaseDate(ECBase::ECString &dateText);

} // namespace Online
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"
#include "DADM.h"
#include "DateTimeLocalization.h"
#include "LocString.h"
#include "SmartData/Attribute.h"
#include "SmartData/AttributeFormatters.h"
#include "GUI/GUIContentManager.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "SmartData/IAttribute.h"
#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "PRCContent.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include <stddef.h>
#include <time.h>
#include <sstream>
#include "AbilityInstance.h"

extern CClientExoApp *g_clientExoApp;

namespace ECResMan
{
void __cdecl ReloadChangedResources(bool flag);

} // namespace ECResMan
unsigned int __cdecl Crc32Wide(const void *data, int length);

typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *> AttrMap;

typedef SmartData::Attribute<AttrMap, SmartData::NamedMemberLookup> NamedAttribute;

namespace SmartData
{
class NullAttribute;

extern NullAttribute g_nullAttribute;

} // namespace SmartData

namespace Messages
{
bool Send(void *message, void *receiver);

} // namespace Messages
inline Messages::Private::MessageHandler::MessageHandler()
{
}

bool __fastcall OpenWebPage(OnlineFeatures *self, ECBase::ECString url); // 0x004796B0

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

class PRCInstalledContent;

typedef ECBase::ECDynArray<PRCInstalledContent *> ContentArray;

static __forceinline PRCInstalledContent *&ContentAt(ContentArray *a, unsigned n)
{
    if (!(n < a->InlineSize()))
        _invalid_parameter_noinfo();
    PRCInstalledContent **slot = &a->RawFirstRef()[n];
    _ReadWriteBarrier();
    return *slot;
}

static __forceinline PRCInstalledContent *&ContentIndex(ContentArray *a, unsigned n)
{
    if (!(n < a->InlineSize()))
        _invalid_parameter_noinfo();
    if (n < a->InlineSize())
        return ContentAt(a, n);
    return ContentArray::s_default;
}

void __stdcall _CxxThrowException(void *pExceptionObject, void *pThrowInfo);

extern char DAT_00B96CD4;

static __forceinline void RegisterOfferMember(PRCOffer &offer, ECBase::ECString name, SmartData::IAttribute &field)
{
    offer.AddNamedMember(name, &field);
}

using ECBase::ECDynArray;

using ECBase::ECString;

static __forceinline bool HasRegionalOffer(DADM *dadm, const ECString &region, const ECString &content)
{
    OfferManager::OfferStringArg regionArg = {&region};
    OfferManager::OfferStringArg contentArg = {&content};
    return OfferManager::HasOffer(dadm, regionArg, contentArg);
}

template <> inline __declspec(noinline) unsigned ECBase::ECDynArray<AddInRecord>::GetCount()
{
    return size();
}

template <> inline __declspec(noinline) ECBase::ECString *SmartData::Attribute<ECBase::ECString>::GetValueAddress()
{
    return &this->value;
}

template <>
__forceinline std::pair<const ECBase::ECString *, const ECBase::ECString *> __cdecl std::_Mismatch<
    const ECBase::ECString *, const ECBase::ECString *, std::forward_iterator_tag>(const ECBase::ECString *_First1,
                                                                                   const ECBase::ECString *_Last1,
                                                                                   const ECBase::ECString *_First2,
                                                                                   std::forward_iterator_tag,
                                                                                   std::_Range_checked_iterator_tag)
{
    for (; _First1 != _Last1 && const_cast<ECBase::ECString *>(_First1)->operator==(*_First2); ++_First1, ++_First2)
        ;
    return (std::pair<const ECBase::ECString *, const ECBase::ECString *>(_First1, _First2));
}

namespace SmartData
{
typedef Attribute<ECBase::ECString> ECStringAttribute;

template <>
inline __declspec(noinline) bool operator==
    <ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification>(const ECStringAttribute &a,
                                                                              const ECStringAttribute &b);

} // namespace SmartData
// FUNCTION: 0x004A9510
void __fastcall OnlineFeatures::RequestWalletBalance(ContentManager *)
{
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
        if (f->offerMgr != 0)
        {
            EclipseGame::Get()->GetOnlineFeatures()->offerMgr->RequestWalletBalance();
            return;
        }
    }
}

// FUNCTION: 0x004A9550
void ContentManager::SetWalletBalance(int value)
{
    field_0x18C.Set(value);
}

// FUNCTION: 0x004A9570
bool GUI::GUIContentManager::OpenRedeemCodePage()
{
    ECBase::ECString url(*LocString(0x5b996).GetText());
    ECBase::ECString token(L"");
    if (EclipseGame::Get())
    {
        token = EclipseGame::Get()->GetOnlineFeatures()->GetOnlineToken();
    }
    if (token.size() != 0)
    {
        url.append(ECBase::ECString(L"?token=") + token);
    }
    OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), url);
    return true;
}

// FUNCTION: 0x004A9730 SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004A9770 SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x004A97D0 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x004A97F0 SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetNumber

template <> unsigned int SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Get() const throw();

template <>
bool SmartData::operator==
    <ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>(
        const ECStringAttribute &a, const ECStringAttribute &b);

template <> ECBase::ECString SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::GetText();

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCInstalledContent *> >::IsValid();

template <> ECBase::ECString SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::GetText();

template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCOffer *> >::GetValue();

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCOffer *> >::GetMemberName(
    ECBase::ECDynArray<PRCOffer *> *array, unsigned int index);

template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCDownloadingContent *> >::GetValue();

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCDownloadingContent *> >::GetMemberName(
    ECBase::ECDynArray<PRCDownloadingContent *> *array, unsigned int index);

template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCInstalledContent *> >::GetValue();

template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCInstalledContent *> >::GetMemberName(
    ECBase::ECDynArray<PRCInstalledContent *> *array, unsigned int index);

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCDownloadingContent *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCOffer *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

// FUNCTION: 0x004A9810 ECBase::ECDynArray<PRCInstalledContent*>::At
template void *ECBase::ECDynArray<PRCInstalledContent *>::At(unsigned int);

extern __declspec(selectany) bool (*const g_emit_ECStringAttr_eq)(const SmartData::ECStringAttribute &,
                                                                  const SmartData::ECStringAttribute &) =
    &SmartData::operator==
    <ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>;

// Next unique content identifier (PRCContent::s_nextId in the executable).
int PRCContent::s_nextId;

// FUNCTION: 0x004A9840 ECBase::ECDynArray<PRCDownloadingContent* >::At
template void *ECBase::ECDynArray<PRCDownloadingContent *>::At(unsigned int);

// FUNCTION: 0x004A9870 ECBase::ECDynArray<PRCOffer* >::At
template void *ECBase::ECDynArray<PRCOffer *>::At(unsigned int);

// FUNCTION: 0x004A98A0
template <>
inline __declspec(noinline) bool SmartData::operator==
    <ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>(
        const ECStringAttribute &a, const ECStringAttribute &b)
{
    return const_cast<ECStringAttribute &>(a).GetValueAddress()->operator==(
        *const_cast<ECStringAttribute &>(b).GetValueAddress());
}

// FUNCTION: 0x004A98E0
PRCContent::PRCContent() : a58(0), a68(0), a78(false), a88(false), a98(false), aA8(ECBase::ECString())
{
    AddNamedMember(L"UniqueId", &a58);
    AddNamedMember(L"DirtyFlags", &a68);
    AddNamedMember(L"DetailsViewed", &a78);
    AddNamedMember(L"BioWareContent", &a88);
    AddNamedMember(L"MeetsRequirements", &a98);
    AddNamedMember(L"GameVersion", &aA8);
    a58.Set(s_nextId++);
    a68.Set(3);
    a78.Set(false);
}

static __forceinline void RegisterDownloadMember(PRCDownloadingContent *content, ECBase::ECString name,
                                                 SmartData::IAttribute *field)
{
    content->AddNamedMember(name, field);
}

// From src/Data/0x004A9C40_SmartData_SmartObject_GetClassInfo.cpp
// FUNCTION: 0x004A9C40
Messages::ClassInfo *SmartData::SmartObject::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/Data/0x004A9C80_SmartData_SmartObject_Clone.cpp
// FUNCTION: 0x004A9C80
SmartData::SmartObject *SmartData::SmartObject::Clone()
{
    return new SmartObject(*this);
}

// FUNCTION: 0x004A9D20
PRCContent::~PRCContent()
{
}

// FUNCTION: 0x004A9DE0
PRCDownloadingContent::PRCDownloadingContent(ECBase::ECString *contentId, int status, int percent, int requestId)
    : a0d0(0), a0e0(ECBase::ECString()), a108(0), a118(0), a128(ECBase::ECString()), a150(ECBase::ECString()),
      a178(ECBase::ECString()), a1a0(ECBase::ECString()), a1c8(ECBase::ECString()), a1f0(ECBase::ECString()),
      a218(ECBase::ECString()), a240(0), a250(0)
{
    RegisterDownloadMember(this, L"Name", &a0e0);
    RegisterDownloadMember(this, L"Status", &a108);
    RegisterDownloadMember(this, L"DownloadPercent", &a118);
    RegisterDownloadMember(this, L"DADMRequestId", &a0d0);
    RegisterDownloadMember(this, L"Image", &a128);
    RegisterDownloadMember(this, L"Title", &a150);
    RegisterDownloadMember(this, L"Rating", &a178);
    RegisterDownloadMember(this, L"Publisher", &a1a0);
    RegisterDownloadMember(this, L"ReleaseDate", &a1c8);
    RegisterDownloadMember(this, L"Description", &a1f0);
    RegisterDownloadMember(this, L"FileSize", &a218);
    RegisterDownloadMember(this, L"DownloadFailCount", &a240);
    RegisterDownloadMember(this, L"InstallFailCount", &a250);
    a240.Set(0);
    a250.Set(0);
    *a0e0.GetValueAddress() = *contentId;
    a0e0.NotifyObservers();
    *a108.GetValueAddress() = status;
    a108.NotifyObservers();
    *a118.GetValueAddress() = percent;
    a118.NotifyObservers();
    a0d0.Set(requestId);
    a128.GetValueAddress()->Assign(L"Default_Missing");
    a128.NotifyObservers();
    a150.Set(*contentId);
    a178.GetValueAddress()->Assign(L"Rating Here");
    a178.NotifyObservers();
    a1a0.GetValueAddress()->Assign(L"Publisher Here");
    a1a0.NotifyObservers();
    a1c8.GetValueAddress()->Assign(L"ReleaseDate Here");
    a1c8.NotifyObservers();
    a1f0.GetValueAddress()->Assign(L"Description Here");
    a1f0.NotifyObservers();
    a218.GetValueAddress()->Assign(L"File Size Here");
    a218.NotifyObservers();
    offerInfoLoaded = 0;
}

wchar_t *AddInItem::s_trimChars = L"\t\n ";

// FUNCTION: 0x004AA6E0
PRCDownloadingContent::~PRCDownloadingContent()
{
}

// From src/Online/0x004AA820_ContentManager_ShowPendingPopup.cpp
// FUNCTION: 0x004AA820
void ContentManager::ShowPendingPopup()
{
    if (field_0x1EC != 0 && g_clientExoApp != 0)
    {
        OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
        PRCGUIShared *cm = f->prcGuiShared;
        int mode = g_clientExoApp->GetGameMode();
        if (cm != 0 && (mode == 0 || mode == 3))
        {
            SaveLoadProxy *p = g_clientExoApp->saveLoadProxy;
            if (p == 0 || p->savingEnabled.Get())
            {
                char r = cm->ShowInstallContentPopup();
                field_0x1EC = (r != 1);
            }
        }
    }
}

// FUNCTION: 0x004AA890
void __cdecl Online::ParseReleaseDate(ECBase::ECString &dateText)
{
    int day;
    int month;
    int year;
    if (swscanf_s(dateText.c_str(), L"%d/%d/%d", &day, &month, &year) == 3)
    {
        tm t = {};
        t.tm_mon = month - 1;
        t.tm_mday = day;
        t.tm_year = year - 1900;
        __time64_t time = _mktime64(&t);
        if (time >= 0)
        {
            DateTimeLocalization::FormatDate(time, &dateText);
        }
    }
}

// From src/Online/0x004AA940_ContentManager_MarkOffersDirty.cpp
// FUNCTION: 0x004AA940
void ContentManager::MarkOffersDirty()
{
    int *p = field_0x58.GetValueAddress();
    *p = *p + 1;
    field_0x58.NotifyObservers();
}

// From src/Online/0x004AA960_ContentManager_MarkProgressDirty.cpp
// FUNCTION: 0x004AA960
void ContentManager::MarkProgressDirty()
{
    int *p = field_0x68.GetValueAddress();
    *p = *p + 1;
    field_0x68.NotifyObservers();
}

#pragma warning(disable : 4716)

// From src/Online/0x004AA980_ContentManager_MarkStatusDirty.cpp
// FUNCTION: 0x004AA980
void ContentManager::MarkStatusDirty()
{
    int *p = field_0x78.GetValueAddress();
    *p = *p + 1;
    field_0x78.NotifyObservers();
}

// FUNCTION: 0x004AA9A0
template <> const void *ECBase::ECDynArray<AddInItem>::At(unsigned int index) const
{
    const AddInItem *result;
    if (index < InlineSize())
    {
        if (!(index < InlineSize()))
            _invalid_parameter_noinfo();
        result = this->_Myfirst + index;
    }
    else
    {
        result = &s_default;
    }
    return result;
}

// From src/Data/0x004AA9F0_SmartData_IAttribute_FindMember.cpp
// FUNCTION: 0x004AA9F0
void *SmartData::IAttribute::FindMember(unsigned int token)
{
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x004AAA40
unsigned GUI::GUIContentManager::ContentIdAt(unsigned index)
{
    unsigned result = 0;
    ContentArray *a = reinterpret_cast<ContentManager *>(this)->field_0x88.GetValueAddress();
    if (index < a->InlineSize())
    {
        if (index < a->InlineSize())
            result = (unsigned)ContentIndex(a, index);
        else
            result = (unsigned)ContentArray::s_default;
    }
    return result;
}

// FUNCTION: 0x004AAAB0
void ContentManager::RefreshPurchaseOffer()
{
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
        OfferManager *manager = online->offerMgr;
        if (manager != 0)
        {
            ECBase::ECDynArray<AddInItem> *items = manager->GetAddInItems();
            if (items != 0)
            {
                unsigned int index = 0;
                if (items->GetCount() > 0)
                {
                    ECBase::ECString *key = field_0xDC.GetValueAddress();

                    do
                    {
                        if (!(*items)[index].w38.operator==(*key))
                        {
                            ++index;
                            continue;
                        }
                        else
                        {
                            const ECBase::ECDynArray<AddInItem> *constItems = items;
                            field_0x104.Set(static_cast<const AddInItem *>(constItems->At(index))->w00);
                            field_0x12C.Set(static_cast<const AddInItem *>(constItems->At(index))->w118);
                            field_0x154.Set(static_cast<const AddInItem *>(constItems->At(index))->w1c);
                            return;
                        }
                    } while (index < items->GetCount());
                }
            }
        }
    }
    field_0xDC.Set(L"");
    field_0x104.Set(L"");
    field_0x12C.Set(L"");
    field_0x154.Set(L"");
}

// From src/Online/0x004AACF0_ContentManager_FindDownloadingContent.cpp
// FUNCTION: 0x004AACF0
int ContentManager::FindDownloadingContent(ECBase::ECString *contentId)
{
    int result = -1;
    ECBase::ECDynArray<PRCDownloadingContent *> *arr = field_0xA4.GetValueAddress();
    int count = (arr->RawFirst() == 0) ? 0 : (int)(arr->RawLast() - arr->RawFirst());
    int i = 0;
    while (i < count)
    {
        PRCDownloadingContent **piVar4 = &(*arr)[i];
        if ((*piVar4)->a0e0.GetValueAddress()->operator==(*contentId))
        {
            result = i;
            break;
        }
        i = i + 1;
    }
    return result;
}

// FUNCTION: 0x004AAD80
bool ContentManager::CopyAddInItemToDownloadingContent(const ECBase::ECString &contentId,
                                                       PRCDownloadingContent *content)
{
    PRCDownloadingContent *dc = content;
    bool found = false;
    OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
    if (f->offerMgr != 0)
    {
        ECBase::ECDynArray<AddInItem> *arr = f->offerMgr->GetAddInItems();
        if (arr != 0)
        {
            unsigned count = arr->InlineSize();
            unsigned i = 0;
            if (count > 0)
            {
                do
                {
                    AddInItem *item = &(*arr)[i];
                    ECBase::ECDynArray<PRCItem> &attrs = item->v1c0;
                    unsigned n = attrs.InlineSize();
                    unsigned j = 0;
                    if (n > 0)
                    {
                        do
                        {
                            PRCItem *a = &attrs[j];
                            if (a->name == contentId)
                            {
                                dc->a128.Set(item->w118);
                                dc->a150.Set(item->w00);
                                dc->a178.Set(item->wc4);
                                dc->a1a0.Set(item->w168);
                                dc->a1c8.Set(item->wa8);
                                dc->a1f0.Set(item->w1c);
                                dc->a88.Set(item->isBioWare);
                                dc->a218.Set(item->w184);
                                dc->aA8.Set(item->w8c);
                                *dc->a68.GetValueAddress() |= 1;
                                dc->a68.NotifyObservers();
                                found = true;
                                break;
                            }
                            j = j + 1;
                        } while (j < n);
                    }
                    i = i + 1;
                } while (i < count);
            }
        }
    }
    return found;
}

// FUNCTION: 0x004AAFD0
bool ContentManager::FillDownloadingContentFromOffer(void *contentIdArg, void *contentArg)
{
    const ECBase::ECString &contentId = *static_cast<const ECBase::ECString *>(contentIdArg);
    PRCDownloadingContent *content = static_cast<PRCDownloadingContent *>(contentArg);
    bool result = false;
    OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
    if (features->offerMgr != 0)
    {
        ECBase::ECDynArray<Offer> *list = features->offerMgr->GetOfferList();
        if (list != 0)
        {
            unsigned int count = list->InlineSize();
            for (unsigned int i = 0; i < count; ++i)
            {
                Offer &offer = (*list)[i];
                if (offer.contentId == contentId)
                {
                    if (!offer.title.empty())
                    {
                        content->a128.Set(offer.image);
                        if (!ECResMan::Manager()->HasResource(offer.image + L".dds"))
                        {
                            if (!ECResMan::Manager()->HasResource(offer.image + L".png"))
                            {
                                content->a128.Set(L"DefaultAddIn");
                            }
                        }
                        content->a150.Set(offer.title);
                        content->a178.Set(offer.rating);
                        content->a1a0.Set(offer.publisher);
                        content->a1c8.Set(offer.releaseDate);
                        content->a1f0.Set(offer.description);
                        content->a218.Set(offer.size);
                        content->a88.Set(*(bool *)&offer.isBioWare);
                        content->aA8.Set(offer.gameVersion);
                        *(unsigned char *)&content->offerInfoLoaded = 1;
                        *content->a68.GetValueAddress() |= 1;
                        content->a68.NotifyObservers();
                        Online::ParseReleaseDate(*content->a1c8.GetValueAddress());
                        result = true;
                    }
                    break;
                }
            }
        }
    }
    return result;
}

// From src/Online/0x004AB290_ContentManager_IncrementDownloadFailCount.cpp
// FUNCTION: 0x004AB290
int ContentManager::IncrementDownloadFailCount(void *contentId)
{
    int result = 0;
    ECBase::ECDynArray<PRCDownloadingContent *> *arr = field_0xA4.GetValueAddress();
    int idx = FindDownloadingContent(static_cast<ECBase::ECString *>(contentId));
    if (idx != -1)
    {
        int *counter = (*arr->GetOrDefault(idx))->a240.GetValueAddress();
        *counter += 1;
        (*arr->GetOrDefault(idx))->a240.NotifyObservers();
        result = (*arr->GetOrDefault(idx))->a240.Get();
    }
    field_0xA4.NotifyObservers();
    return result;
}

// From src/Online/0x004AB360_ContentManager_IncrementInstallFailCount.cpp
// FUNCTION: 0x004AB360
int ContentManager::IncrementInstallFailCount(void *contentId)
{
    int result = 0;
    ECBase::ECDynArray<PRCDownloadingContent *> *arr = field_0xA4.GetValueAddress();
    int idx = FindDownloadingContent(static_cast<ECBase::ECString *>(contentId));
    if (idx != -1)
    {
        int *counter = (*arr->GetOrDefault(idx))->a250.GetValueAddress();
        *counter += 1;
        (*arr->GetOrDefault(idx))->a250.NotifyObservers();
        result = (*arr->GetOrDefault(idx))->a250.Get();
    }
    field_0xA4.NotifyObservers();
    return result;
}

// From src/Online/0x004AB430_ContentManager_SelectPurchaseOffer.cpp
// FUNCTION: 0x004AB430
void ContentManager::SelectPurchaseOffer(void *offerId)
{
    field_0x17C.Set(false);
    field_0xDC.Set(*static_cast<const ECBase::ECString *>(offerId));
    RefreshPurchaseOffer();
}

// From src/Online/0x004AB470_ContentManager_RefreshPurchaseState.cpp
// FUNCTION: 0x004AB470
void ContentManager::RefreshPurchaseState()
{
    field_0x17C.Set(false);
    ECBase::ECDynArray<PRCDownloadingContent *> *downloads = field_0xA4.GetValueAddress();
    int dlCount;
    if (downloads->RawFirst() == 0)
        dlCount = 0;
    else
        dlCount = (int)(downloads->RawLast() - downloads->RawFirst());
    if (EclipseGame::Get() == 0)
        return;
    OfferManager *om = EclipseGame::Get()->GetOnlineFeatures()->offerMgr;
    if (om == 0)
        goto refresh_downloads;
    if (!(g_emptyString == (const wchar_t *)0))
        goto refresh_downloads;
    {
        ECBase::ECDynArray<Offer> *offers = (ECBase::ECDynArray<Offer> *)om->GetOfferList();
        ECBase::ECDynArray<AddInItem> *addins = om->GetAddInItems();
        if (offers != 0 && addins != 0)
        {
            int n = addins->GetCount();
            int osz = offers->size();
            int i = 0;
            if (n > 0)
            {
                ECBase::ECString *target = field_0xDC.GetValueAddress();
                do
                {
                    if (((AddInItem *)addins->At(i))->w38 == *target)
                    {
                        bool all = true;
                        unsigned int j = 0;
                        while (j < ElemAt(addins, i, &ECBase::ECDynArray<AddInItem>::s_default)->v1c0.InlineSize())
                        {
                            bool found = false;
                            for (int k = 0; k < osz; k++)
                            {
                                Offer *o = ElemAt(offers, k, &ECBase::ECDynArray<Offer>::s_default);
                                AddInItem *a2 = ElemAt(addins, i, &ECBase::ECDynArray<AddInItem>::s_default);
                                PRCItem *s = ElemAt(&a2->v1c0, j, &ECBase::ECDynArray<PRCItem>::s_default);
                                if (s->name == o->contentId)
                                {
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
    for (int d = 0; d < dlCount; d++)
    {
        PRCDownloadingContent **p1 = ElemAt(downloads, d, &ECBase::ECDynArray<PRCDownloadingContent *>::s_default);
        if ((char)(*p1)->offerInfoLoaded == 0)
        {
            PRCDownloadingContent **p2 = ElemAt(downloads, d, &ECBase::ECDynArray<PRCDownloadingContent *>::s_default);
            FillDownloadingContentFromOffer(
                (*ElemAt(downloads, d, &ECBase::ECDynArray<PRCDownloadingContent *>::s_default))
                    ->a0e0.GetValueAddress(),
                *p2);
        }
    }
    MarkProgressDirty();
}

// From src/Online/0x004AB7C0_ContentManager_RemoveDownloadingContent.cpp
// FUNCTION: 0x004AB7C0
void ContentManager::RemoveDownloadingContent(void *contentId)
{
    int index = FindDownloadingContent(static_cast<ECBase::ECString *>(contentId));
    if (index != -1)
    {
        field_0xA4.GetValueAddress()->RemoveAt(index);
    }
    field_0xA4.NotifyObservers();
    MarkProgressDirty();
}

// FUNCTION: 0x004AB810 SmartData::Attribute<ECBase::ECDynArray<int>,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// From src/Data/0x004AB890_SmartData_IAttribute_AddMember.cpp
// FUNCTION: 0x004AB890
void SmartData::IAttribute::AddMember(unsigned int key, void *value)
{
    this->NotifyObservers();
}

// FUNCTION: 0x004AB8A0 SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x004AB920
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCInstalledContent *> >::GetMemberName(
    ECBase::ECDynArray<PRCInstalledContent *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x004AB9A0 SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x004AB9C0 SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x004AB9F0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCInstalledContent *> >::GetValue()
{
    PRCInstalledContent *obj = *(PRCInstalledContent **)view->GetOrDefault(index);
    if (obj != 0)
        return (char *)obj + 0x1c;
    return 0;
}

// FUNCTION: 0x004ABA30 SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x004ABAB0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCDownloadingContent *> >::GetMemberName(
    ECBase::ECDynArray<PRCDownloadingContent *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x004ABB30 SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x004ABB50 SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x004ABB80
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCDownloadingContent *> >::GetValue()
{
    PRCDownloadingContent **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x004ABBC0 SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x004ABC40
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCOffer *> >::GetMemberName(
    ECBase::ECDynArray<PRCOffer *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x004ABCC0 SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x004ABCE0 SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x004ABD10
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCOffer *> >::GetValue()
{
    PRCOffer **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x004ABDE0 SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x004ABFB0 ECBase::ECDynArray<ECBase::ECString>::operator==

// FUNCTION: 0x004ABFD0 ECBase::ECDynArray<ECBase::ECString>::operator!=

// FUNCTION: 0x004AC0A0
PRCInstalledContent::~PRCInstalledContent()
{
}

// From src/Online/0x004AC250_PRCOffer_PRCOffer.cpp
// FUNCTION: 0x004AC250
PRCOffer::~PRCOffer()
{
}

// FUNCTION: 0x004AC430 ECBase::ECDynArray<ECBase::ECString>::ECDynArray
template ECBase::ECDynArray<ECBase::ECString>::ECDynArray(const ECBase::ECDynArray<ECBase::ECString> &);

// FUNCTION: 0x004AC490 ECBase::ECDynArray<ECBase::ECString>::operator=

// From src/Online/0x004AC4F0_ContentManager_ClearDirtyFlags.cpp
// FUNCTION: 0x004AC4F0
void ContentManager::ClearDirtyFlags()
{
    ECBase::ECDynArray<PRCOffer *> v1(*field_0xC0.GetValueAddress());
    int count = (int)v1.size();
    for (int i = 0; i < count; ++i)
    {
        PRCContent *o = *DynAtOrDefault<PRCOffer>(v1, i);
        o->a68.Set(0);
    }
    field_0xC0.NotifyObservers();

    ECBase::ECDynArray<PRCDownloadingContent *> v2(*field_0xA4.GetValueAddress());
    count = (int)v2.size();
    for (int i = 0; i < count; ++i)
    {
        PRCContent *o = *DynAtOrDefault<PRCDownloadingContent>(v2, i);
        o->a68.Set(0);
    }
    field_0xA4.NotifyObservers();

    ECBase::ECDynArray<PRCInstalledContent *> v3(*field_0x88.GetValueAddress());
    count = (int)v3.size();
    for (int i = 0; i < count; ++i)
    {
        PRCContent *o = *DynAtOrDefault<PRCInstalledContent>(v3, i);
        o->a68.Set(0);
    }
    field_0x88.NotifyObservers();
}

// FUNCTION: 0x004AC6B0 SmartData::Attribute<ECBase::ECDynArray<int>,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004AC730 SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004AC7B0 SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x004AC7F0 ECBase::ECDynArray<?*>::DeleteAll

// FUNCTION: 0x004AC900 SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004AC980 SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004ACA00 SmartData::Attribute<ECBase::ECDynArray<int>,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x004ACA40 SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004ACAC0 ECBase::ECDynArray<ECBase::ECString>::Reset
template void __cdecl ECBase::ECDynArray<ECBase::ECString>::Reset(int, void *);

// FUNCTION: 0x004ACB30 ECBase::ECDynArray<int>::Reset
template void __cdecl ECBase::ECDynArray<int>::Reset(int, void *);

static __forceinline OfferManager *PurchaseOfferManager(OnlineFeatures *features)
{
    return features->offerMgr;
}

// FUNCTION: 0x004ACB90
PRCInstalledContent::PRCInstalledContent(AddInRecord &record)
    : aD0(ECBase::ECString()), microContentId(ECBase::ECString()), status(false), hadAuthenticationFailures(false),
      requiresAuthorization(false), authorized(false), a160(ECBase::ECString()), a188(ECBase::ECString()),
      a1B0(ECBase::ECString()), a1D8(ECBase::ECString()), a200(ECBase::ECString()), a228(ECBase::ECString()),
      a250(ECBase::ECString()), a278(ECBase::ECDynArray<int>(0)), a294(ECBase::ECDynArray<ECBase::ECString>(0)),
      a2B0(ECBase::ECDynArray<ECBase::ECString>(0)), a2CC(false)
{
    AddNamedMember(L"Name", &aD0);
    AddNamedMember(L"MicroContentID", &aD0);
    AddNamedMember(L"Status", &status);
    AddNamedMember(L"HadAuthenticationFailures", &hadAuthenticationFailures);
    AddNamedMember(L"RequiresAuthorization", &requiresAuthorization);
    AddNamedMember(L"Authorized", &authorized);
    AddNamedMember(L"ReleaseDate", &a160);
    AddNamedMember(L"Version", &a188);
    AddNamedMember(L"Publisher", &a1B0);
    AddNamedMember(L"Rating", &a1D8);
    AddNamedMember(L"RatingDescription", &a200);
    AddNamedMember(L"Description", &a228);
    AddNamedMember(L"Image", &a250);
    AddNamedMember(L"PreRequisites", &a278);
    AddNamedMember(L"PreRequisiteMicroContentIDs", &a294);
    AddNamedMember(L"PreRequisiteTitles", &a2B0);
    AddNamedMember(L"UpdateAvailable", &a2CC);

    *aD0.GetValueAddress() = record.w38;
    *microContentId.GetValueAddress() = record.w1c;
    bool *flag = status.GetValueAddress();
    *flag = record.enabled;
    *a160.GetValueAddress() = record.we0;
    *a188.GetValueAddress() = record.wfc;
    *a1B0.GetValueAddress() = record.w134;
    *a1D8.GetValueAddress() = record.w8c;
    *a200.GetValueAddress() = record.wa8;
    *a228.GetValueAddress() = record.w54;
    *a250.GetValueAddress() = record.w70;
    flag = a88.GetValueAddress();
    *flag = record.b15c;
    hadAuthenticationFailures.Set(record.b160);
    flag = a98.GetValueAddress();
    *flag = record.b177;
    requiresAuthorization.Set(record.b15e);
    authorized.Set(record.b15f);
    aA8.Set(record.w118);
    a78.Set(record.b174);
    a2CC.Set(false);
    for (unsigned int i = 0; i < record.v294.size(); ++i)
    {
        a278.GetValueAddress()->push_back(record.v294[i].productId);
        a294.GetValueAddress()->push_back(record.v294[i].w00);
        a2B0.GetValueAddress()->push_back(record.v294[i].w24);
    }
    aD0.NotifyObservers();
    microContentId.NotifyObservers();
    status.NotifyObservers();
    a160.NotifyObservers();
    a188.NotifyObservers();
    a1B0.NotifyObservers();
    a1D8.NotifyObservers();
    a200.NotifyObservers();
    a228.NotifyObservers();
    a250.NotifyObservers();
    a88.NotifyObservers();
    a278.NotifyObservers();
    a294.NotifyObservers();
    a2B0.NotifyObservers();
    a98.NotifyObservers();
}

// FUNCTION: 0x004AD8E0
PRCOffer::PRCOffer(AddInItem *record)
    : a0D0(ECBase::ECString()), a0F8(ECBase::ECString()), a120(ECBase::ECString()), a148(0), a158(ECBase::ECString()),
      a180(ECBase::ECString()), a1A8(ECBase::ECString()), a1D0(ECBase::ECString()), a1F8(ECBase::ECString()),
      a220(ECBase::ECString()), a248(0), a258(0), a268(ECBase::ECString()), a290(ECBase::ECDynArray<int>(0)),
      a2AC(ECBase::ECDynArray<ECBase::ECString>(0)), a2C8(ECBase::ECDynArray<ECBase::ECString>(0)),
      a2E4(ECBase::ECDynArray<int>(0)), a300(ECBase::ECDynArray<ECBase::ECString>(0)), a31C(false),
      a32C(ECBase::ECString())
{
    RegisterOfferMember(*this, L"ID", a0D0);
    RegisterOfferMember(*this, L"Title", a0F8);
    RegisterOfferMember(*this, L"ReleaseDate", a120);
    RegisterOfferMember(*this, L"Languages", a148);
    RegisterOfferMember(*this, L"Version", a158);
    RegisterOfferMember(*this, L"Publisher", a180);
    RegisterOfferMember(*this, L"Rating", a1A8);
    RegisterOfferMember(*this, L"RatingDescription", a1D0);
    RegisterOfferMember(*this, L"Description", a1F8);
    RegisterOfferMember(*this, L"Image", a220);
    RegisterOfferMember(*this, L"Price", a248);
    RegisterOfferMember(*this, L"PresentationFlags", a258);
    RegisterOfferMember(*this, L"Comments", a268);
    RegisterOfferMember(*this, L"PreRequisites", a290);
    RegisterOfferMember(*this, L"PreRequisiteMicroContentIDs", a2AC);
    RegisterOfferMember(*this, L"PreRequisiteTitles", a2C8);
    // Register the two parallel ID arrays in one full expression.
    RegisterOfferMember(*this, L"PRCIDs", a2E4), RegisterOfferMember(*this, L"PRCMicroContentIDs", a300);
    RegisterOfferMember(*this, L"FileSize", a32C);

    *a0D0.GetValueAddress() = record->w38;
    *a0F8.GetValueAddress() = record->w00;
    *a120.GetValueAddress() = record->wa8;
    {
        unsigned int *p = a148.GetValueAddress();
        *p = record->itemFlags;
    }
    *a158.GetValueAddress() = record->w70;
    *a180.GetValueAddress() = record->w168;
    *a1A8.GetValueAddress() = record->wc4;
    *a1D0.GetValueAddress() = record->we0;
    *a1F8.GetValueAddress() = record->w1c;
    *a220.GetValueAddress() = record->w118;
    {
        int *p = a248.GetValueAddress();
        *p = record->price;
    }
    {
        int *p = a258.GetValueAddress();
        *p = record->presentationFlags;
    }
    {
        bool *p = a88.GetValueAddress();
        *p = record->isBioWare;
    }
    {
        bool *p = a98.GetValueAddress();
        *p = record->isGameVersionCompatible;
    }
    aA8.Set(record->w8c);
    a78.Set(record->hasBeenSeen);
    *a32C.GetValueAddress() = record->w184;

    for (unsigned int i = 0; i < record->v1c0.size(); ++i)
    {
        a2E4.GetValueAddress()->push_back(record->v1c0[i].id);
        a300.GetValueAddress()->push_back(record->v1c0[i].name);
    }

    for (unsigned int i = 0; i < record->v1b0.size(); ++i)
    {
        a290.GetValueAddress()->push_back(record->v1b0[i].productId);
        a2AC.GetValueAddress()->push_back(record->v1b0[i].w00);
        a2C8.GetValueAddress()->push_back(record->v1b0[i].w24);
    }

    a0F8.NotifyObservers();
    a0D0.NotifyObservers();
    a120.NotifyObservers();
    a148.NotifyObservers();
    a158.NotifyObservers();
    a180.NotifyObservers();
    a1A8.NotifyObservers();
    a1D0.NotifyObservers();
    a1F8.NotifyObservers();
    a220.NotifyObservers();
    a248.NotifyObservers();
    a258.NotifyObservers();
    a88.NotifyObservers();
    a290.NotifyObservers();
    a2AC.NotifyObservers();
    a2C8.NotifyObservers();
    a2E4.NotifyObservers();
    a300.NotifyObservers();
    a98.NotifyObservers();
    a32C.NotifyObservers();
}

// From src/Online/0x004AE9B0_ContentManager_ContentManager.cpp
// FUNCTION: 0x004AE9B0
ContentManager::ContentManager()
    : SmartData::SmartObject(), field_0x58(0), field_0x68(0), field_0x78(0),
      field_0x88(ECBase::ECDynArray<PRCInstalledContent *>(0)),
      field_0xA4(ECBase::ECDynArray<PRCDownloadingContent *>(0)), field_0xC0(ECBase::ECDynArray<PRCOffer *>(0)),
      field_0xDC(ECBase::ECString()), field_0x104(ECBase::ECString()), field_0x12C(ECBase::ECString()),
      field_0x154(ECBase::ECString()), field_0x17C(false), field_0x18C(0), field_0x19C(0), field_0x1AC(false),
      field_0x1BC(false), field_0x1CC(false), field_0x1DC(false), field_0x1F0(0)
{
    field_0x58.Set(0);
    field_0x68.Set(0);
    field_0x78.Set(0);
    field_0x18C.Set(-2);
    field_0x19C.Set(0);
    field_0x1AC.Set(false);
    field_0xDC.Set(L"");
    field_0x104.Set(L"");
    field_0x12C.Set(L"");
    field_0x154.Set(L"");
    field_0x17C.Set(false);
    field_0x1EC = 0;
    field_0x1BC.Set(true);
    field_0x1CC.Set(true);
    field_0x1DC.Set(true);

    SmartData::TokenManager::Get()->RegisterToken(L"ContentManager", this);
    AddNamedMember(L"PRCInstalledContentList", &field_0x88);
    AddNamedMember(L"PRCDownloadingContentList", &field_0xA4);
    AddNamedMember(L"PRCOffersList", &field_0xC0);
    AddNamedMember(L"WalletBalance", &field_0x18C);
    AddNamedMember(L"PurchasePrice", &field_0x19C);
    AddNamedMember(L"PurchaseOfferId", &field_0xDC);
    AddNamedMember(L"EntitlementQueryActive", &field_0x1AC);
    AddNamedMember(L"PurchaseOfferTitle", &field_0x104);
    AddNamedMember(L"PurchaseOfferImage", &field_0x12C);
    AddNamedMember(L"PurchaseOfferDescription", &field_0x154);
    AddNamedMember(L"PurchaseAlreadyOwn", &field_0x17C);
    AddNamedMember(L"DirtyOfferCount", &field_0x58);
    AddNamedMember(L"DirtyProgressCount", &field_0x68);
    AddNamedMember(L"DirtyStatusCount", &field_0x78);
    AddNamedMember(L"JournalOfferListVisible", &field_0x1BC);
    AddNamedMember(L"JournalProgressListVisible", &field_0x1CC);
    AddNamedMember(L"JournalEnabledListVisible", &field_0x1DC);
}

// From src/Online/0x004AF4B0_ContentManager_StaticClassInfo.cpp
// FUNCTION: 0x004AF4B0
// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass 0x004AF550.
inline __declspec(noinline) Messages::ClassInfo *ContentManager::StaticClassInfo(){
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

// From src/Online/0x004AF510_ContentManager_GetClassInfo.cpp
// FUNCTION: 0x004AF510
Messages::ClassInfo *ContentManager::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x004AF550
void ContentManager::RegisterClass()
{
    Messages::ClassInfo *info = StaticClassInfo();
    if (info->id == -1)
    {
        SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x004AF570 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004AF5A0 SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004AF620 SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004AF6A0 SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004AF720
ContentManager::ContentManager(const ContentManager &other)
    : SmartData::SmartObject(other), field_0x58(other.field_0x58), field_0x68(other.field_0x68),
      field_0x78(other.field_0x78), field_0x88(other.field_0x88), field_0xA4(other.field_0xA4),
      field_0xC0(other.field_0xC0), field_0xDC(other.field_0xDC), field_0x104(other.field_0x104),
      field_0x12C(other.field_0x12C), field_0x154(other.field_0x154), field_0x17C(other.field_0x17C),
      field_0x18C(other.field_0x18C), field_0x19C(other.field_0x19C), field_0x1AC(other.field_0x1AC),
      field_0x1BC(other.field_0x1BC), field_0x1CC(other.field_0x1CC), field_0x1DC(other.field_0x1DC),
      field_0x1EC(other.field_0x1EC), field_0x1F0(other.field_0x1F0)
{
}

// From src/Online/0x004AF900_ContentManager_ContentManager.cpp
// FUNCTION: 0x004AF900
ContentManager::~ContentManager()
{
    field_0x88.GetValueAddress()->DeleteAll(false);
    field_0x88.NotifyObservers();
    field_0xA4.GetValueAddress()->DeleteAll(false);
    field_0xA4.NotifyObservers();
    field_0xC0.GetValueAddress()->DeleteAll(false);
    field_0xC0.NotifyObservers();
}

// From
// src/Online/0x004AF720_ContentManager_ContentManager_constContentManager.cpp
// From src/Online/0x004AFAE0_ContentManager_UpdateOfferList.cpp
// FUNCTION: 0x004AFAE0
void ContentManager::UpdateOfferList()
{
    bool added = false;
    bool removed = false;
    AddInsManager *records = EclipseGame::Get()->GetAddInManager();
    AttrOffer *offersAttr = &field_0xC0;
    ECBase::ECDynArray<PRCOffer *> *offers = offersAttr->GetValueAddress();

    if (EclipseGame::Get() != 0 && EclipseGame::Get()->GetOnlineFeatures()->offerMgr != 0)
    {
        ECBase::ECDynArray<AddInItem> *items = EclipseGame::Get()->GetOnlineFeatures()->offerMgr->GetAddInItems();
        if (items != 0)
        {
            for (unsigned int i = 0; i < items->GetCount(); ++i)
            {
                bool removeOffer = false;
                AddInItem &item = (*items)[i];
                for (unsigned int j = 0; j < item.v1c0.InlineSize(); ++j)
                {
                    bool found = false;
                    bool isDownloading = (FindDownloadingContent(&item.v1c0[j].name) != -1);
                    bool needsReinstall = false;
                    for (unsigned int k = 0; k < records->GetCount(); ++k)
                    {
                        if ((*records)[k].w1c == item.v1c0[j].name)
                        {
                            found = true;
                            if ((*records)[k].b15e != 0 && (*records)[k].b15f == 0)
                            {
                                needsReinstall = true;
                                break;
                            }
                        }
                    }
                    if (needsReinstall || (!found && !isDownloading))
                    {
                        bool alreadyInOffers = false;
                        for (unsigned int m = 0; m < offers->size(); ++m)
                        {
                            if (*(*offers)[m]->a0D0.GetValueAddress() == item.w38)
                            {
                                alreadyInOffers = true;
                                break;
                            }
                        }
                        if (!alreadyInOffers)
                        {
                            PRCOffer *newOffer = new PRCOffer(&item);
                            offers->push_back(newOffer);
                            added = true;
                            removeOffer = false;
                        }
                        break;
                    }
                    if (j == item.v1c0.InlineSize() - 1)
                    {
                        removeOffer = true;
                    }
                }
                if (removeOffer)
                {
                    for (unsigned int m = 0; m < offers->size(); ++m)
                    {
                        if (*(*offers)[m]->a0D0.GetValueAddress() == (*items)[i].w38)
                        {
                            offers->RemoveAt(m);
                            removed = true;
                            break;
                        }
                    }
                }
            }

            for (int i = (int)offers->InlineSize() - 1; i >= 0; --i)
            {
                bool found = false;
                for (unsigned int j = 0; j < items->GetCount(); ++j)
                {
                    if (*(*offers)[i]->a0D0.GetValueAddress() == (*items)[j].w38)
                    {
                        (*offers)[i]->a78.Set(*(bool *)&(*items)[j].hasBeenSeen);
                        found = true;
                        break;
                    }
                }
                if (!found)
                {
                    offers->RemoveAt(i);
                    removed = true;
                }
            }

            if (added || removed)
            {
                MarkOffersDirty();
            }
        }
    }

    offersAttr->NotifyObservers();
}

// From src/Online/0x004B0120_ContentManager_UpdateInstalledContentList.cpp
// FUNCTION: 0x004B0120
void ContentManager::UpdateInstalledContentList()
{
    typedef SmartData::Attribute<bool> AttrBool;
    bool added = false;
    bool removed = false;
    AddInsManager *records = EclipseGame::Get()->GetAddInManager();
    ECBase::ECDynArray<PRCInstalledContent *> *list = field_0x88.GetValueAddress();

    for (unsigned int i = 0; i < records->GetCount(); ++i)
    {
        unsigned int j = 0;
        for (; j < list->size(); ++j)
        {
            if (*(*list)[j]->microContentId.GetValueAddress() == (*records)[i].w1c)
            {
                AttrBool *attr = &(*list)[j]->status;
                attr->Set((*records)[i].enabled);
                attr = &(*list)[j]->hadAuthenticationFailures;
                attr->Set((*records)[i].b160);
                attr = &(*list)[j]->requiresAuthorization;
                attr->Set((*records)[i].b15e);
                attr = &(*list)[j]->authorized;
                attr->Set((*records)[i].b15f);
                goto nextRecord;
            }
        }
        {
            PRCInstalledContent *content = new PRCInstalledContent((*records)[i]);
            list->push_back(content);
            added = true;
        }
    nextRecord:;
    }

    for (int i = (int)list->size() - 1; i >= 0; --i)
    {
        unsigned int j = 0;
        for (; j < records->GetCount(); ++j)
        {
            if (*(*list)[i]->microContentId.GetValueAddress() == (*records)[j].w1c)
            {
                AttrBool *attr = &(*list)[i]->a78;
                attr->Set((*records)[j].b174);
                goto nextInstalled;
            }
        }
        list->RemoveAt(i);
        removed = true;
    nextInstalled:;
    }

    field_0x88.NotifyObservers();
    if (added || removed)
        MarkStatusDirty();
}

// From src/Online/0x004B0660_ContentManager_Refresh.cpp
// FUNCTION: 0x004B0660
void ContentManager::Refresh(char refresh_wallet, char refresh_content)
{
    UpdateInstalledContentList();
    if (refresh_content != 0)
    {
        UpdateOfferList();
        RefreshPurchaseOffer();
    }
    if (refresh_wallet != 0)
    {
        OnlineFeatures::RequestWalletBalance(this);
    }
}

// FUNCTION: 0x004B0690
bool ContentManager::ConfirmPurchase()
{
    if (EclipseGame::Get() != 0)
    {
        OfferManager *manager = EclipseGame::Get()->GetOnlineFeatures()->offerMgr;
        if (manager != 0 && EclipseGame::Get()->GetOnlineFeatures()->storeAvailable != 0)
        {
            ECBase::ECDynArray<int> &ids = field_0x1F0;
            if (ids.InlineSize() != 0)
            {
                PurchaseOfferManager(EclipseGame::Get()->GetOnlineFeatures())->RequestPurchase(ids);
                ids.Clear(false);
                if (g_clientExoApp != 0)
                {
                    IGUISystem *guiSystem = g_clientExoApp->guiSystem;
                    if (guiSystem != 0)
                    {
                        guiSystem->ShowScene(0x3d);
                    }
                    CCParty *party = g_clientExoApp->GetParty();
                    if (party != 0)
                    {
                        party = g_clientExoApp->GetParty();
                        party->notifications.RemoveByType(9);
                    }
                }
            }
        }
    }
    return true;
}

float DAT_00c2b2ec = std::numeric_limits<float>::infinity();

double DAT_00c2b2f0 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00ACEB10 `dynamic initializer for 'DAT_00c2b2ec''

// FUNCTION: 0x00ACEB20 `dynamic initializer for 'DAT_00c2b2f0''

// FUNCTION: 0x00ACEB30 `dynamic initializer for 'DAT_00c2b314''
// FUNCTION: 0x00AD5680 `dynamic atexit destructor for 'DAT_00c2b314''
ECBase::ECString DAT_00c2b314(L"paperdoll");

// FUNCTION: 0x00ACEB50 `dynamic initializer for 'DAT_00c2b2f8''
// FUNCTION: 0x00AD5690 `dynamic atexit destructor for 'DAT_00c2b2f8''
ECBase::ECString DAT_00c2b2f8(L"player");

// FUNCTION: 0x00ACEB70 `dynamic initializer for 'ECBase::ECDynArray<PrereqItem>::s_default''

// FUNCTION: 0x00AD56D0 `dynamic atexit destructor for 'ECBase::ECDynArray<PrereqItem>::s_default''

// From src/Online/0x004B07B0_ContentManager_ClearPurchaseList.cpp
// FUNCTION: 0x004B07B0
bool ContentManager::ClearPurchaseList()
{
    field_0x1F0.Clear(false);
    return true;
}

// From src/Online/0x004B07C0_ContentManager_UpdateDownloadProgress.cpp
// FUNCTION: 0x004B07C0
int ContentManager::UpdateDownloadProgress(ECBase::ECString *contentId, int status, int percent, int requestId,
                                           bool update, bool refresh)
{
    ECBase::ECDynArray<PRCDownloadingContent *> *v = field_0xA4.GetValueAddress();
    ECBase::ECString *id = contentId;
    int idx = FindDownloadingContent(id);
    if (idx == -1)
    {
        PRCDownloadingContent *item = new PRCDownloadingContent(id, status, percent, requestId);
        v->push_back(item);
        idx = v->InlineSize() - 1;
        FillDownloadingContentFromOffer(id, (*v)[idx]);
        if (static_cast<char>((*v)[idx]->offerInfoLoaded) == 0)
            CopyAddInItemToDownloadingContent(*id, (*v)[idx]);
    }
    if (update)
    {
        (*v)[idx]->a108.Set(status);
        (*v)[idx]->a118.Set(percent);
        (*v)[idx]->a0d0.Set(requestId);
        *(*v)[idx]->a68.GetValueAddress() |= 2;
        (*v)[idx]->a68.NotifyObservers();
        MarkProgressDirty();
    }
    field_0xA4.NotifyObservers();
    if (refresh)
    {
        if (EclipseGame::Get() != 0)
            Refresh(0, 1);
        MarkProgressDirty();
    }
    return idx;
}

// From src/Online/0x004B0A40_ContentManager_AddDownloadingContentForOffer.cpp
// FUNCTION: 0x004B0A40
void ContentManager::AddDownloadingContentForOffer(const ECBase::ECString &offerId)
{
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
        if (f->offerMgr != 0)
        {
            ECBase::ECDynArray<AddInItem> *arr = f->offerMgr->GetAddInItems();
            if (arr != 0)
            {
                int count = (int)arr->InlineSize();
                unsigned search = 0;
                if (0 < count)
                {
                    while (true)
                    {
                        AddInItem *item = getOffer(arr, search);
                        if (item->w38 == offerId)
                            break;
                        if ((int)++search >= count)
                            return;
                    }
                    unsigned i = search;
                    unsigned j;
                    if (i != (unsigned)-1)
                    {
                        AddInsManager *mgr = EclipseGame::Get()->GetAddInManager();
                        AddInItem *a = static_cast<AddInItem *>(arr->At(i));
                        int n = (int)a->v1c0.InlineSize();
                        j = 0;
                        if (0 < n)
                        {
                            do
                            {
                                AddInItem *selected = getOffer(arr, i);
                                int found = FindDownloadingContent(getSub(selected, j));
                                bool has = false;
                                unsigned k = 0;
                                if (k < mgr->GetCount())
                                {
                                    do
                                    {
                                        selected = getOffer(arr, i);
                                        if (getRecord(mgr, k)->w1c == *getSub(selected, j))
                                        {
                                            has = true;
                                            break;
                                        }
                                        ++k;
                                    } while (k < mgr->GetCount());
                                }
                                if (found == -1 && !has)
                                {
                                    selected = getOffer(arr, i);
                                    UpdateDownloadProgress(getSub(selected, j), 3, 0, -1, false, true);
                                }
                                j++;
                            } while ((int)j < n);
                        }
                    }
                }
            }
        }
    }
}

// From
// src/Online/0x004B0D80_ContentManager_AddDownloadingContentForSelectedOffer.cpp
// FUNCTION: 0x004B0D80
void ContentManager::AddDownloadingContentForSelectedOffer()
{
    ECBase::ECString *offerId = field_0xDC.GetValueAddress();
    AddDownloadingContentForOffer(*offerId);
}

// FUNCTION: 0x004B0F00 SmartData::Attribute<ECBase::ECDynArray<int>,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x004B0F80 SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// From src/Online/0x004B1010_ContentManager_Clone.cpp
// FUNCTION: 0x004B1010
SmartData::SmartObject *ContentManager::Clone()
{
    return new ContentManager(*this);
}

// FUNCTION: 0x004B10A0
int ContentManager::ValidatePurchase()
{
    ClearPurchaseList();
    if (!EclipseGame::Get() || !EclipseGame::Get()->GetOnlineFeatures()->offerMgr)
        return 7;
    if (!EclipseGame::Get()->GetOnlineFeatures()->storeAvailable)
        return 1;
    if (field_0x18C.Get() != -3 && field_0x18C.Get() < 0)
        return 6;
    OfferManager *offerManager = EclipseGame::Get()->GetOnlineFeatures()->offerMgr;
    ECDynArray<AddInItem> *items = offerManager->GetAddInItems();
    if (!items || items->GetCount() <= 0u)
        return 7;
    AddInsManager *addIns = EclipseGame::Get()->GetAddInManager();
    ECDynArray<int> productIds(0);
    __declspec(align(8)) AddInItem item;
    bool foundItem = false;
    for (unsigned i = 0; i < items->GetCount(); ++i)
    {
        if (static_cast<AddInItem *>(items->At(i))->w38 == *field_0xDC.GetValueAddress())
        {
            item = *static_cast<AddInItem *>(items->At(i));
            foundItem = true;
            break;
        }
    }
    if (!foundItem)
        return 4;
    ECDynArray<PRCItem> &contents = item.v1c0;
    int contentCount = contents.InlineSize();
    for (int i = 0; i < contentCount; ++i)
    {
        if (FindDownloadingContent(&contents[i].name) != -1)
            return 8;
    }
    unsigned itemIndex;
    bool missing = false;
    bool unavailable = false;
    bool allOwned = true;
    for (itemIndex = 0; itemIndex < contents.InlineSize(); ++itemIndex)
    {
        if (EclipseGame::Get())
        {
            OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
            DADM *downloadManager = &features->dadm;
            if (downloadManager)
            {
                bool missingOffer;
                {
                    ECString region(L"dragonage_na");
                    missingOffer = !HasRegionalOffer(downloadManager, region, contents[itemIndex].name);
                }
                if (missingOffer)
                {
                    allOwned = false;
                    break;
                }
            }
        }
        for (unsigned j = 0; j < addIns->GetCount(); ++j)
        {
            if (contents[itemIndex].name.EqualsNoCase((*addIns)[j].w1c))
            {
                if (!(*addIns)[j].enabled)
                    missing = true;
                if (!(*addIns)[j].b175 || !(*addIns)[j].b176)
                    unavailable = true;
            }
        }
    }
    if (allOwned)
    {
        if (missing)
            return 9;
        if (unavailable)
            return 11;
        return 5;
    }
    ECDynArray<PRCOffer *> &offers = *field_0xC0.GetValueAddress();
    bool selected = false;
    for (unsigned i = 0; i < offers.size(); ++i)
    {
        if (offers[i]->a0D0 == field_0xDC)
        {
            selected = true;
            break;
        }
    }
    if (!selected)
        return 10;
    productIds.push_back(contents[0].id);
    int price = item.price;
    ECDynArray<PrereqItem> &prerequisites = item.v1b0;
    for (itemIndex = 0; itemIndex < prerequisites.InlineSize(); ++itemIndex)
    {
        bool installed = false;
        for (unsigned j = 0; j < addIns->GetCount(); ++j)
        {
            if (prerequisites[itemIndex].w00 == (*addIns)[j].w1c)
            {
                installed = true;
                break;
            }
        }
        if (!installed && EclipseGame::Get())
        {
            OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
            DADM *downloadManager = &features->dadm;
            if (downloadManager && HasRegionalOffer(downloadManager, L"dragonage_na", prerequisites[itemIndex].w00))
                installed = true;
        }
        if (!installed)
            productIds.push_back(prerequisites[itemIndex].productId);
    }
    if (!productIds.empty())
    {
        ClearPurchaseList();
        for (unsigned i = 0; i < productIds.size(); ++i)
        {
            int &id = productIds[i];
            if (field_0x1F0.IndexOf(id) == -1)
                field_0x1F0.push_back(id);
        }
        field_0x19C.Set(price);
        return 0;
    }
    return 7;
}

// From src/Data/0x004B19E0_ParseUIntFromWString.cpp
// FUNCTION: 0x004B19E0
void ParseUIntFromWString(const ECBase::ECString &text, unsigned int *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

// From src/Data/0x004B1A90_FormatUIntToWString.cpp
// FUNCTION: 0x004B1A90 FormatUIntToWString

template <>
__declspec(noinline) inline unsigned int SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Get() const
    throw()
{
    return value;
}

// FUNCTION: 0x004B1B80 SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x004B1BC0 SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetTextInto

// FUNCTION: 0x004B1BF0
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString text;
    unsigned int value = Get();
    FormatUIntToWString(&value, &text);
    return text;
}

// FUNCTION: 0x00541980 ECBase::ECDynArray<int>::operator=

// FUNCTION: 0x006AF070 SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::HasMember

// FUNCTION: 0x007267D0
template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCInstalledContent *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

// FUNCTION: 0x0072BA80 SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberCount
