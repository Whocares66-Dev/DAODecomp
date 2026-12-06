// The original translation unit of the object 0x00497360..0x004A49B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/OnlinePCH.h"
#include <limits>

// File-scope constants in .rdata (0x00AEC328..0x00AEC33B).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kOfferManagerEpsilon = 0.000001f; // 0x00AEC328
extern const float kOfferManagerPi = 3.1415927f;     // 0x00AEC32C
extern const float kOfferManagerZero = 0.0f;         // 0x00AEC330
extern const float kOfferManagerStep = 0.01f;        // 0x00AEC334
extern const float kOfferManagerHalf = 0.5f;         // 0x00AEC338

#include <sstream>
#include "SmartData/AttributeFormatters.h"
#include "Offer.h"
#include <windows.h>
#include "AddInItem.h"
#include <tinyxml.h>
#include "AddInItemPriorityLess.h"
#include "DateTimeLocalization.h"
#include "EclipseGame.h"
#include "CreatureAbilities.h"
#include "CodexEntry.h"
#include "CutscenePlayer.h"
#include "OfferManager.h"
#pragma intrinsic(_ReadWriteBarrier)

namespace Online
{
void __cdecl ParseReleaseDate(ECBase::ECString &);

} // namespace Online
#include "IGUISystem.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include <intrin.h>
#include "ECResMan/ResMan.h"
#include "OnlineFeatures.h"
#include "ContentManager.h"
#include "AddInsManager.h"
#include "MD5.h"

bool IsLogSuppressed();

#include "CClientOptions.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "HttpManager.h"
#include "Online/HttpRequest.h"
#include "CTlkTable.h"
#include "ECFileAccess/Aliases.h"
#include "OfferTag.h"
#include <algorithm>
#include <stdlib.h>
#include <string.h>

extern AddInsManager g_addInsManager;

extern CClientOptions *g_ClientOptions;

extern CTlkTable *g_tlkTable;

// From src/Online/0x0049B310_OfferManager_Update.cpp

extern "C" void _ReadBarrier();

#pragma intrinsic(_ReadBarrier)

__forceinline AddInItem &PickElem(ECBase::ECDynArray<AddInItem> *a, AddInItem *first, unsigned int i)
{
    if (i < (first == 0 ? 0 : (unsigned int)(a->RawLast() - first)))
    {
        _ReadBarrier();
        return first[i];
    }
    return ECBase::ECDynArray<AddInItem>::s_default;
}

__forceinline AddInItem &PickValue(ECBase::ECDynArray<AddInItem> *a, AddInItem *first, unsigned int i)
{
    if (i < (first == 0 ? 0 : (unsigned int)(a->RawLast() - first)))
    {
        _ReadBarrier();
        return a->RawFirst()[i];
    }
    return ECBase::ECDynArray<AddInItem>::s_default;
}

// From src/Online/0x00497A30_OfferManager_ReleaseOfferSource.cpp

static __forceinline void ReplaceAllStr(ECBase::ECString &s, const ECBase::ECString &from, const ECBase::ECString &to)
{
    s.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

// out of line in the exe (0x004C3F90)
template __declspec(noinline) void ECBase::PoolString::resize(ECBase::PoolString::size_type);

// Defined below as COMDAT (0x00498490).
template <> inline void *ECBase::ECDynArray<Offer>::At(unsigned int);

// the character's address, clamped to the terminator past the end
// (std::wstring's checked element access)
static __forceinline wchar_t *ClampedCharAt(ECBase::ECString *s, unsigned int i)
{
    if (i <= s->size())
    {
        return const_cast<wchar_t *>(s->c_str()) + i;
    }
    _ReadWriteBarrier();
    unsigned int n = s->size();
    return const_cast<wchar_t *>(s->c_str()) + n;
}

// From src/Online/0x00497360_Offer_Offer.cpp
static __forceinline ECBase::ECString *TelemetryText(const ECBase::ECString &text)
{
    return const_cast<ECBase::ECString *>(&text);
}

// FUNCTION: 0x00497360
Offer::Offer()
{
}

// From src/Online/0x00497460_Offer_Offer.cpp
// FUNCTION: 0x00497460
Offer::~Offer()
{
}

// FUNCTION: 0x00497560
bool AddInItem::HasFlag(unsigned int mask) const
{
    if (presentationFlags & mask)
        return true;
    return false;
}

// FUNCTION: 0x00497570
bool AddInItem::CheckGameVersion()
{
    isGameVersionCompatible = true;
    EclipseGame *eg = EclipseGame::Get();
    ECBase::ECString s = eg->platform->GetExecutableVersion();
    int i = s.find(L'.', 0) + 1;
    unsigned j = s.find(L'.', i);
    s = s.Left(j);
    double a = w8c.WideToFloat();
    int ok = a <= (double)s.WideToFloat();
    isGameVersionCompatible = isGameVersionCompatible & ok;
    return isGameVersionCompatible;
}

// FUNCTION: 0x00497670
bool OfferManager::AddOfferSource(const ECBase::ECString *a, const ECBase::ECString *b, int priority,
                                  bool withSubfolders)
{
    bool result = false;
    if (withSubfolders)
    {
        if (ECResMan::Manager()->AddSource(&(ECBase::ECString(L"OFFERS:") + *a + L"\\" + *b), 1, priority, 0, 0, 0,
                                           0) != 0)
        {
            result = true;
        }
        else if (ECResMan::Manager()->AddSource(&(ECBase::ECString(L"BUILD_OFFERS:") + *a + L"\\" + *b), 1, priority, 0,
                                                0, 0, 0) != 0)
        {
            result = true;
        }
    }
    else
    {
        if (ECResMan::Manager()->AddSource(&(ECBase::ECString(L"OFFERS:") + *a + L"\\" + *b), 0, priority, 0, 0, 0,
                                           0) != 0)
        {
            result = true;
        }
        else if (ECResMan::Manager()->AddSource(&(ECBase::ECString(L"BUILD_OFFERS:") + *a + L"\\" + *b), 0, priority, 0,
                                                0, 0, 0) != 0)
        {
            result = true;
        }
    }
    return result;
}

// FUNCTION: 0x00497A30
bool OfferManager::ReleaseOfferSource(const ECBase::ECString &name)
{
    if (!ECResMan::Manager()->ReleaseSource(ECBase::ECString(L"OFFERS:") + name))
    {
        return false;
    }
    if (!ECResMan::Manager()->ReleaseSource(ECBase::ECString(L"BUILD_OFFERS:") + name))
    {
        return false;
    }
    _ReadWriteBarrier();
    return true;
}

// FUNCTION: 0x00497B60
ECBase::ECDynArray<Offer> *OfferManager::GetOfferList()
{
    return &offers;
}

// FUNCTION: 0x00497B70 std::vector<Offer>::size
template std::vector<Offer>::size_type std::vector<Offer>::size() const;

// From src/Online/0x00497B90_Offer_Offer_constOffer.cpp
// FUNCTION: 0x00497B90
Offer::Offer(const Offer &other)
    : contentId(other.contentId), version(other.version), downloadUrl(other.downloadUrl), moduleId(other.moduleId),
      key(other.key), image(other.image), title(other.title), rating(other.rating), publisher(other.publisher),
      releaseDate(other.releaseDate), description(other.description), grantDate(other.grantDate), size(other.size),
      gameVersion(other.gameVersion)
{
    isBioWare = other.isBioWare;
    emailUsedForRequest = other.emailUsedForRequest;
    flag172 = other.flag172;
    isOlderThanADay = other.isOlderThanADay;
}

// From src/Online/0x00497DD0_Offer_operator.cpp
// FUNCTION: 0x00497DD0
Offer &Offer::operator=(const Offer &other)
{
    contentId = other.contentId;
    version = other.version;
    downloadUrl = other.downloadUrl;
    moduleId = other.moduleId;
    key = other.key;
    image = other.image;
    title = other.title;
    rating = other.rating;
    publisher = other.publisher;
    releaseDate = other.releaseDate;
    description = other.description;
    grantDate = other.grantDate;
    size = other.size;
    gameVersion = other.gameVersion;
    isBioWare = other.isBioWare;
    emailUsedForRequest = other.emailUsedForRequest;
    flag172 = other.flag172;
    isOlderThanADay = other.isOlderThanADay;
    return *this;
}

// FUNCTION: 0x00498130
bool Offer::ParseDate(SYSTEMTIME *systemTime)
{
    if (!systemTime || !grantDate.length())
    {
        return false;
    }

    unsigned int pos = grantDate.find(L'-', 0);
    systemTime->wYear = (WORD)grantDate.CheckedSubstring(0, pos).WideToLong();
    unsigned start = pos + 1;
    bool result = true;
    result &= (systemTime->wYear != 0) & (pos != -1);
    pos = grantDate.find(L'-', start);
    ECBase::ECString month = grantDate.CheckedSubstring(start, pos - start);
    if (month.find(L'0', 0) == 0)
    {
        month = month.Right(month.length() - 1);
    }
    systemTime->wMonth = (WORD)month.WideToLong();
    start = pos + 1;
    result &= (systemTime->wMonth != 0) & (pos != -1);
    pos = grantDate.find(L'T', start);
    ECBase::ECString day = grantDate.CheckedSubstring(start, pos - start);
    if (day.find(L'0', 0) == 0)
    {
        day = day.Right(day.length() - 1);
    }
    systemTime->wDay = (WORD)day.WideToLong();
    start = pos + 1;
    result &= (systemTime->wDay != 0) & (pos != -1);
    pos = grantDate.find(L':', start);
    ECBase::ECString hour = grantDate.CheckedSubstring(start, pos - start);
    if (hour.find(L'0', 0) == 0)
    {
        hour = hour.Right(hour.length() - 1);
    }
    systemTime->wHour = (WORD)hour.WideToLong();
    result &= (systemTime->wHour != 0) & (pos != -1);
    systemTime->wMinute = 0;
    systemTime->wSecond = 0;
    systemTime->wMilliseconds = 0;
    systemTime->wDayOfWeek = 0;
    return result;
}

// Declared in include/SmartData/Attribute.h (required out-of-line definition).
template <> short SmartData::Attribute<short, SmartData::NoMemberLookup>::Get() const throw()
{
    return value;
}

template <> ECBase::ECString SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetText();

// Folded with 0x004A1CA0 in DAOrigins.exe (125B); forward-declared in TokenManager.cpp.
template <> ECBase::ECString SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    IntegerToECString(reinterpret_cast<int>(Get()), &result);
    return result;
}

// FUNCTION: 0x00498440 ECBase::ECDynArray<Offer>::At
template const void *ECBase::ECDynArray<Offer>::At(unsigned int) const;

// FUNCTION: 0x00498490
template <> inline void *ECBase::ECDynArray<Offer>::At(unsigned int index)
{
    if (index < size())
        return &(index < InlineSize() ? CheckedAt(index) : s_default);
    return &s_default;
}

// FUNCTION: 0x004984E0 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>

// FUNCTION: 0x00498550 SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x004985C0 SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x004985F0 SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetNumber

// FUNCTION: 0x00498650 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>

// FUNCTION: 0x00498680 SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00498830
void Offer::MarkStaleIfOlderThanADay()
{
    SYSTEMTIME now;
    SYSTEMTIME date;
    double nowVariant;
    double dateVariant;
    int r;

    isOlderThanADay = 0;
    GetSystemTime(&now);
    if (ParseDate(&date))
    {
        SystemTimeToVariantTime(&now, &nowVariant);
        SystemTimeToVariantTime(&date, &dateVariant);
        if (nowVariant - dateVariant > 1.0)
        {
            r = 1;
        }
        else
        {
            r = 0;
        }
        isOlderThanADay = r;
    }
}

static __forceinline AddInItem &UncheckedGet(ECBase::ECDynArray<AddInItem> &arr, unsigned int i)
{
    AddInItem *first = (AddInItem *volatile &)arr.RawFirstRef();
    unsigned int sz = first ? (unsigned int)(arr.RawLast() - first) : 0;
    if (i < sz)
        return ((AddInItem *volatile &)arr.RawFirstRef())[i];
    return ECBase::ECDynArray<AddInItem>::s_default;
}

wchar_t *AddInItem::s_trimChars = L"\t\n ";

// Out of line in ECString.cpp; declaring avoids an 8-pass std::basic_string::resize chain.
template <>
void std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::resize(size_type);

static __forceinline AddInItem &AtIndex(ECBase::ECDynArray<AddInItem> &arr, unsigned int n)
{
    if (arr.RawFirst() != 0 && n < arr.size())
        return arr.ElementAt(n);
    return ECBase::ECDynArray<AddInItem>::s_default;
}

static __forceinline AddInItem &CheckedOrDefault(ECBase::ECDynArray<AddInItem> &arr, unsigned int n)
{
    if (n < arr.InlineSize())
        return arr.CheckedAt(n);
    return ECBase::ECDynArray<AddInItem>::s_default;
}

static __forceinline Offer &CheckedOrDefaultOffer(ECBase::ECDynArray<Offer> &arr, unsigned int n)
{
    if (n < arr.InlineSize())
        return arr.CheckedAt(n);
    return ECBase::ECDynArray<Offer>::s_default;
}

static __forceinline const ECBase::ECString &FindAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

// FUNCTION: 0x004988B0
void OfferManager::DecodeObfuscatedString(ECBase::ECString *key, ECBase::ECString *s)
{
    if (!s->empty())
    {
        if (!key->empty())
        {
            unsigned char digest[16];
            memset(digest, 0, sizeof(digest));
            MD5 md5;
            md5.HashString((WString *)key, digest);
            int k = 0;
            for (unsigned i = 0; i < (unsigned)s->size(); i += 2)
            {
                if (k == 0x10)
                {
                    k = 0;
                }
                unsigned char b = (unsigned char)(L"0x" + s->CheckedSubstring(i, 2)).WideToLong();
                b ^= digest[k];
                *ClampedCharAt(s, i >> 1) = (wchar_t)(b + 0x30);
                k++;
            }
            s->resize((unsigned)s->size() >> 1);
        }
    }
}

// FUNCTION: 0x00498C10
Offer::Offer(const ECBase::ECString &p1, const ECBase::ECString &p2, const ECBase::ECString &p3, ECBase::ECString *p4,
             const ECBase::ECString &p5, const ECBase::ECString &p6, const ECBase::ECString &p7,
             const ECBase::ECString &p8, const ECBase::ECString &p9, const ECBase::ECString &p10,
             const ECBase::ECString &p11, const ECBase::ECString &p12, const ECBase::ECString &p13,
             const ECBase::ECString &p14, unsigned char p15, unsigned char p16, unsigned char p17)
    : contentId(p1), version(p2), downloadUrl(p3), key(p5), image(p6), title(p7), rating(p8), publisher(p9),
      releaseDate(p10), description(p11), grantDate(p12), size(p13), gameVersion(p14)
{
    isBioWare = p15;
    emailUsedForRequest = p16;
    flag172 = p17;
    isOlderThanADay = 0;
    moduleId = p4->WideToLong();
    MarkStaleIfOlderThanADay();
}

// FUNCTION: 0x00498D90
bool AddInItem::IsComplete()
{
    _ReadWriteBarrier();
    if (w38.size() != 0)
    {
        if (presentationFlags != -1 && offerType != -1 && priority != -1 && price != -1)
        {
            return true;
        }
    }
    return false;
}

// From src/Online/0x00498DC0_OfferManager_ApplyTextureQuality.cpp
// FUNCTION: 0x00498DC0
void OfferManager::ApplyTextureQuality(int quality)
{
    if (offersLoaded)
    {
        ECBase::ECString current, previous;
        int value;
        switch (quality)
        {
        default:
            current.Assign(L"medium");
            previous.Assign(L"high");
            value = 1;
            break;
        case 2:
            current.Assign(L"high");
            previous.Assign(L"medium");
            value = 2;
            break;
        }
        int count = (int)addIns0.InlineSize();
        for (int i = count - 1; i >= 0; --i)
        {
            if (CheckedOrDefault(addIns0, i).textureQuality != value &&
                CheckedOrDefault(addIns0, i).isGameVersionCompatible)
            {
                switch (CheckedOrDefault(addIns0, i).offerType)
                {
                case 0: {
                    ECBase::ECString base(L"core");
                    base = base + "\\" + L"textures" + "\\";
                    ReleaseOfferSource(static_cast<AddInItem *>(addIns0.At(i))->w38 + "\\" + base + L"patch_" +
                                       previous);
                    ReleaseOfferSource(static_cast<AddInItem *>(addIns0.At(i))->w38 + "\\" + base + previous);
                    AddOfferSource(&static_cast<AddInItem *>(addIns0.At(i))->w38, &(base + current + L"\\"), 0x30d3d,
                                   true);
                    AddOfferSource(&static_cast<AddInItem *>(addIns0.At(i))->w38, &(base + L"patch_" + current + L"\\"),
                                   0x30d3d, true);
                    static_cast<AddInItem *>(addIns0.At(i))->textureQuality = value;
                }
                break;
                case 1:
                case 2: {
                    ECBase::ECString base(L"core");
                    base = base + "\\" + L"textures" + "\\";
                    ReleaseOfferSource(static_cast<AddInItem *>(addIns0.At(i))->w38 + "\\" + base + L"patch_" +
                                       previous);
                    ReleaseOfferSource(static_cast<AddInItem *>(addIns0.At(i))->w38 + "\\" + base + previous);
                    AddOfferSource(&static_cast<AddInItem *>(addIns0.At(i))->w38, &(base + current + L"\\"), 0x30d3d,
                                   true);
                    AddOfferSource(&static_cast<AddInItem *>(addIns0.At(i))->w38, &(base + L"patch_" + current + L"\\"),
                                   0x30d3d, true);
                    static_cast<AddInItem *>(addIns0.At(i))->textureQuality = value;
                }
                break;
                }
            }
        }
    }
}

// the text argument as the telemetry call takes it (a pointer to the caller's
// temporary)

// FUNCTION: 0x00499880
void OfferManager::SendAddInTelemetry()
{
    bool changed = false;
    unsigned int i = 0;
    if (addIns0.GetCount() > 0)
    {
        ECBase::ECDynArray<AddInItem> &prev = addIns;
        do
        {
            bool missing = true;
            for (unsigned int j = 0; j < prev.Count(); ++j)
            {
                if (UncheckedGet(addIns0, i).w38 == UncheckedGet(prev, j).w38)
                {
                    missing = false;
                    break;
                }
            }
            changed |= missing;
            if (missing && EclipseGame::Get())
            {
                ECBase::ECString *name = &UncheckedGet(addIns0, i).w38;
                EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x504f4152, name, 0);
            }
            ++i;
        } while (i < addIns0.GetCount());
        if (changed && EclipseGame::Get())
        {
            offerAlertPending = 1;
            OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
            if (online->contentManager)
                online->contentManager->Refresh(1, 1);
        }
    }
}

// FUNCTION: 0x00499A30
int OfferManager::SetAddInModuleSources(ECBase::ECString *module, unsigned char mount)
{
    int count = 0;
    ECBase::ECString path(L"module");
    ECBase::ECString locale;
    if (g_ClientOptions != 0)
    {
        locale = *g_ClientOptions->attr118.GetValueAddress();
    }

    int priority = 200000;
    for (int i = (int)addIns0.InlineSize() - 1; i >= 0; --i)
    {
        if (AtIndex(addIns0, i).w54.ToLowerAscii() == module->ToLowerAscii())
        {
            ECBase::ECString name = AtIndex(addIns0, i).w38.ToLowerAscii();
            ReplaceAllStr(name, " ", "");
            if (mount != 0)
            {
                if (!AtIndex(addIns0, i).moduleMounted && AtIndex(addIns0, i).isGameVersionCompatible)
                {
                    bool ok = true;
                    ok &= AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &path, priority, false);
                    ok &= AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &(path + FindAlias("CAMP_DATA")), priority,
                                         true);
                    ok &= AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &(path + FindAlias("CAMP_ENV")), priority,
                                         true);
                    ok &= AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &(path + FindAlias("CAMP_AUDIO_SOUND")),
                                         priority - 1, true);
                    ok &= AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &(path + FindAlias("CAMP_AUDIO_VO")),
                                         priority - 2, true);
                    ok &= AddOfferSource(&((AddInItem *)addIns0.At(i))->w38,
                                         &(path + FindAlias("CAMP_LOCALE") + locale + L"\\"), priority - 4, true);
                    ok &= AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &(path + FindAlias("CAMP_PATCH")),
                                         priority - 5, true);
                    ok &= AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &(path + FindAlias("CAMP_OVERRIDE")),
                                         priority - 6, true);
                    g_tlkTable->LoadTables(name);
                    if (ok)
                    {
                        ++count;
                    }
                    ((AddInItem *)addIns0.At(i))->moduleMounted = 1;
                }
            }
            else if (AtIndex(addIns0, i).moduleMounted)
            {
                g_tlkTable->UnloadFile(name);
                path = AtIndex(addIns0, i).w38 + L"\\" + "module";
                ReleaseOfferSource(path + FindAlias("CAMP_OVERRIDE"));
                ReleaseOfferSource(path + FindAlias("CAMP_PATCH"));
                ReleaseOfferSource(path + FindAlias("CAMP_LOCALE") + locale + L"\\");
                ReleaseOfferSource(path + FindAlias("CAMP_AUDIO_VO"));
                ReleaseOfferSource(path + FindAlias("CAMP_AUDIO_SOUND"));
                ReleaseOfferSource(path + FindAlias("CAMP_ENV"));
                ReleaseOfferSource(path + FindAlias("CAMP_DATA"));
                ReleaseOfferSource(path + L"\\");
                AtIndex(addIns0, i).moduleMounted = 0;
            }
        }
        priority -= 7;
    }
    return count;
}

// FUNCTION: 0x0049A640
void OfferManager::GetDecodedOfferText(const Offer *offer, ECBase::ECString &outText)
{
    outText = offer->key;
    if (!outText.empty() && EclipseGame::Get() != 0)
    {
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        ECBase::ECString key;
        if (offer->emailUsedForRequest)
        {
            key = features->strA;
            if (key.empty())
            {
                key = features->strB;
            }
        }
        else
        {
            key = features->accountName2;
        }
        DecodeObfuscatedString(&key, &outText);
    }
}

// FUNCTION: 0x0049A730
void OfferManager::SetOfferSeen(int offerId, bool seen)
{
    for (unsigned i = 0; i < offers.Count(); ++i)
    {
        Offer &offer = CheckedOrDefaultOffer(offers, i);
        if (offer.moduleId == offerId)
        {
            g_addInsManager.MarkAddInSeen(&offer.contentId, seen);
            return;
        }
    }
}

// From src/Online/0x0049A7C0_OfferManager_ResolveAddInImage.cpp
// FUNCTION: 0x0049A7C0
void OfferManager::ResolveAddInImage(unsigned int index)
{
    bool notFound;
    if ((int)index < 0)
        return;
    int count = (int)addIns0.InlineSize();
    if ((int)index >= count)
        return;
    notFound = !ECResMan::Manager()->HasResource(static_cast<AddInItem *>(addIns0.At(index))->w118 + L".dds");
    if (!notFound)
        return;
    notFound = !ECResMan::Manager()->HasResource(static_cast<AddInItem *>(addIns0.At(index))->w118 + L".png");
    if (!notFound)
        return;
    static_cast<AddInItem *>(addIns0.At(index))->w118.Assign(L"DefaultAddIn");
}

// FUNCTION: 0x0049AA90
bool OfferManager::RegisterAddInSources()
{
    ECBase::ECString locale;
    if (g_ClientOptions != 0)
    {
        locale = *g_ClientOptions->attr118.GetValueAddress();
        ApplyTextureQuality(g_ClientOptions->texturePack.Get());
    }
    ECBase::ECString core(L"core");
    int priority = 200000;
    for (int i = (int)addIns0.InlineSize() - 1; i >= 0; --i)
    {
        ECBase::ECString name(AtIndex(addIns0, i).w38);
        ReplaceAllStr(name, " ", "");
        ECBase::ECString tlk = name + L"_c";
        if (!AtIndex(addIns0, i).coreMounted && AtIndex(addIns0, i).isGameVersionCompatible)
        {
            switch (AtIndex(addIns0, i).offerType)
            {
            case 0:
                ReleaseOfferSource(AtIndex(addIns0, i).w38);
                AddOfferSource(&AtIndex(addIns0, i).w38, &(AtIndex(addIns0, i).w38 + L"\\"), priority, true);
                ResolveAddInImage(i);
                g_tlkTable->LoadTables(tlk);
                break;
            case 1:
            case 2:
                AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &core, priority, false);
                AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &(core + FindAlias("CAMP_DATA")), priority, true);
                AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &(core + FindAlias("CAMP_ENV")), priority, true);
                AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &(core + FindAlias("CAMP_AUDIO_SOUND")),
                               priority - 1, true);
                AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &(core + FindAlias("CAMP_AUDIO_VO")), priority - 2,
                               true);
                AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &(core + FindAlias("CAMP_LOCALE") + locale + L"\\"),
                               priority - 4, true);
                AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &(core + FindAlias("CAMP_PATCH")), priority - 5,
                               true);
                AddOfferSource(&((AddInItem *)addIns0.At(i))->w38, &(core + FindAlias("CAMP_OVERRIDE")), priority - 6,
                               true);
                ResolveAddInImage(i);
                g_tlkTable->LoadTables(tlk);
                break;
            }
            AtIndex(addIns0, i).coreMounted = 1;
        }
        priority -= 7;
    }
    return true;
}

// FUNCTION: 0x0049B310
void OfferManager::Update()
{
    if (sourcesReleased != 0)
    {
        return;
    }
    if (addInTelemetryPending != 0)
    {
        addInTelemetryPending = 0;
        SendAddInTelemetry();
    }
    if (offerAlertPending != 0 && g_clientExoApp != 0)
    {
        if (g_clientExoApp->GetGameMode() == 0)
        {
            if (g_clientExoApp->GetParty() != 0)
            {
                CCParty *p = g_clientExoApp->GetParty();
                (&p->notifications)->AddOfferAlert();
                offerAlertPending = 0;
                if (EclipseGame::Get() != 0)
                {
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x504e4f54,
                                                                                 TelemetryText("offer"), 0);
                }
            }
        }
    }
}

// FUNCTION: 0x0049B420
ECBase::ECString OfferManager::GetOfferXmlText(TiXmlElement *xmlElement)
{
    ECBase::ECString result(L"");
    ECBase::ECString text;
    if (g_ClientOptions)
    {
        text = *g_ClientOptions->attr118.GetValueAddress();
        text = text.ToLowerAscii();
        if (xmlElement)
        {
            const TiXmlElement *child = xmlElement->FirstChildElement(text.ToNarrow().c_str());
            const char *s = xmlElement->Attribute("DefaultText");
            if (child && child->ToElement())
                s = child->ToElement()->GetText();
            else if (!s)
                s = xmlElement->GetText();
            if (s)
                result.AssignUtf8(s);
        }
    }
    return result;
}

// FUNCTION: 0x0049B5B0
void OfferManager::HandleWalletResponse(ECBase::ECString *responseText)
{
    TiXmlDocument doc("WalletResponse");
    doc.Parse(responseText->ToNarrow().c_str(), 0, TIXML_ENCODING_UNKNOWN);
    TiXmlNode *node = doc.FirstChild("balance");
    int value = -1;
    if (node != 0 && node->ToElement() != 0 && node->ToElement()->GetText() != 0)
    {
        {
            ECBase::ECString w(node->ToElement()->GetText());
            value = w.WideToLongSigned();
        }
        if (value >= 0)
        {
            if (!IsLogSuppressed())
            {
                if (EngineServices::Get() != 0)
                {
                    ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\OfferManager.cpp", 0x6ea, 0x2e,
                               L"Wallet balance received (%d).", value);
                }
            }
            goto done;
        }
    }
    if (!IsLogSuppressed())
    {
        if (EngineServices::Get() != 0)
        {
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\OfferManager.cpp", 0x728, 0x2e,
                       L"Wallet balance error.");
        }
    }
done:
    if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0)
    {
        if (EclipseGame::Get() != 0)
        {
            OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
            if (f->contentManager != 0)
            {
                f->contentManager->SetWalletBalance(value);
            }
        }
    }
}

// FUNCTION: 0x0049B7B0
bool OfferManager::GetDecodedOfferTextById(int offerId, ECBase::ECString *out)
{
    for (unsigned i = 0; i < offers.Count(); ++i)
    {
        Offer &offer = CheckedOrDefaultOffer(offers, i);
        if (offer.moduleId == offerId)
        {
            GetDecodedOfferText(&offer, *out);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x0049B870
void OfferManager::ClearContentLists()
{
    while (u30.InlineSize() != 0)
    {
        u30.RemoveAt(0);
    }
    while (u40.InlineSize() != 0)
    {
        u40.RemoveAt(0);
    }
    while (u50.InlineSize() != 0)
    {
        u50.RemoveAt(0);
    }
    while (u60.InlineSize() != 0)
    {
        u60.RemoveAt(0);
    }
}

// FUNCTION: 0x0049B9F0 std::vector<OfferTag>::_Tidy

// FUNCTION: 0x0049BC70 ECBase::ECDynArray<OfferTag>::RemoveAt

// FUNCTION: 0x0049C7E0 ECBase::ECDynArray<PrereqItem>::operator=

// FUNCTION: 0x0049C800 ECBase::ECDynArray<PRCItem>::operator=

// FUNCTION: 0x0049CDA0
AddInItem &AddInItem::operator=(const AddInItem &other)
{
    const AddInItem *o = &other;
    w00 = o->w00;
    w1c = o->w1c;
    w38 = o->w38;
    w54 = o->w54;
    w70 = o->w70;
    w8c = o->w8c;
    wa8 = o->wa8;
    wc4 = o->wc4;
    we0 = o->we0;
    wfc = o->wfc;
    w118 = o->w118;
    presentationFlags = o->presentationFlags;
    offerType = o->offerType;
    priority = o->priority;
    flag140 = o->flag140;
    isBioWare = o->isBioWare;
    price = o->price;
    value148 = o->value148;
    w14c = o->w14c;
    w168 = o->w168;
    w184 = o->w184;
    itemFlags = o->itemFlags;
    hasBeenSeen = o->hasBeenSeen;
    coreMounted = o->coreMounted;
    moduleMounted = o->moduleMounted;
    offerSourceMounted = o->offerSourceMounted;
    isGameVersionCompatible = o->isGameVersionCompatible;
    textureQuality = o->textureQuality;
    v1b0 = o->v1b0;
    v1c0 = o->v1c0;
    return *this;
}

// FUNCTION: 0x0049CFE0
inline bool AddInItemPriorityLess::operator()(AddInItem lhs, AddInItem rhs)
{
    return lhs.priority < rhs.priority;
}

// FUNCTION: 0x0049D1E0 std::vector<Offer>::push_back

// FUNCTION: 0x0049D290 std::vector<OfferTag>::push_back

// FUNCTION: 0x0049D330
AddInItem::AddInItem(const AddInItem &other)
    : w00(other.w00), w1c(other.w1c), w38(other.w38), w54(other.w54), w70(other.w70), w8c(other.w8c), wa8(other.wa8),
      wc4(other.wc4), we0(other.we0), wfc(other.wfc), w118(other.w118), presentationFlags(other.presentationFlags),
      offerType(other.offerType), priority(other.priority), flag140(other.flag140), isBioWare(other.isBioWare),
      price(other.price), value148(other.value148), w14c(other.w14c), w168(other.w168), w184(other.w184),
      itemFlags(other.itemFlags), hasBeenSeen(other.hasBeenSeen), coreMounted(other.coreMounted),
      moduleMounted(other.moduleMounted), offerSourceMounted(other.offerSourceMounted),
      isGameVersionCompatible(other.isGameVersionCompatible), textureQuality(other.textureQuality), v1b0(other.v1b0),
      v1c0(other.v1c0)
{
}

// FUNCTION: 0x0049DA50
template <> void ECBase::ECDynArray<Offer>::Clear(bool release)
{
    if (release)
    {
        this->clear();
        std::vector<Offer>().swap(*this);
    }
    else if (this->InlineSize() != 0)
    {
        this->resize(0);
    }
}

namespace SmartData
{
template <class T> void __cdecl StringToValue(const ECBase::ECString &text, T *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

template <class T> void ValueToString(T *value, ECBase::ECString *outString)
{
    std::wstringstream ss;
    ss << *value;
    outString->Assign(ss.str().c_str());
}

} // namespace SmartData
// FUNCTION: 0x0049DB50 ECBase::ECDynArray<OfferTag>::ECDynArray
template ECBase::ECDynArray<OfferTag>::ECDynArray(unsigned int);

// FUNCTION: 0x0049E130
void AddInItem::ParsePRCItem(TiXmlAttribute *element)
{
    PRCItem item;
    int flags = 0;
    if (element)
    {
        do
        {
            const char *name = element->Name();
            const char *text = element->Value();
            if (!strcmp(name, "ProductID"))
            {
                item.id = atol(text);
                flags |= 1;
            }
            else if (!strcmp(name, "microContentID"))
            {
                item.name = text;
                flags |= 2;
            }
            element = element->Next();
        } while (element);
        if (flags == 3)
        {
            v1c0.push_back(item);
            return;
        }
    }
    {
        ECBase::ECString msg;
        ECBase::ECString::Format(&msg, L"Offers.xml : Invalid attribute data found in PRCItem");
    }
}

// FUNCTION: 0x0049E290
void AddInItem::ParsePrereqItem(TiXmlAttribute *element, TiXmlElement *context)
{
    PrereqItem info;
    int state = 0;
    if (element)
    {
        do
        {
            const char *name = element->Name();
            const char *text = element->Value();
            if (!strcmp(name, "ProductID"))
            {
                info.productId = atol(text);
                state |= 1;
            }
            else if (!strcmp(name, "microContentID"))
            {
                info.w00 = text;
                state |= 2;
            }
            else if (!strcmp(name, "Title"))
            {
                {
                    ECBase::ECString title(text);
                    info.w24 = title;
                }
                ECBase::ECString b = OfferManager::GetOfferXmlText(context);
                if (b.size())
                    info.w24 = b;
                state |= 4;
            }
            else
                state |= 0x10;
            element = element->Next();
        } while (element);
        if (state == 7)
        {
            v1b0.push_back(info);
            return;
        }
    }
    {
        ECBase::ECString msg;
        ECBase::ECString::Format(&msg, L"Offers.xml : Invalid attribute data found in PrereqItem");
    }
}

// From src/Online/0x0049E4C0_OfferManager_BuildPresentationLists.cpp
// FUNCTION: 0x0049E4C0
void OfferManager::BuildPresentationLists()
{
    AddInItem *v;
    unsigned int i = 0;
    if (addIns0.GetCount() > 0)
    {
        int off = 0;
        do
        {
            AddInItem *first = addIns0.RawFirst();
            const AddInItem *p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(1))
            {
                v = &PickValue(&addIns0, first, i);
                u30.push_back(v);
            }
            first = addIns0.RawFirst();
            p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(2))
            {
                v = &PickValue(&addIns0, first, i);
                u40.push_back(v);
            }
            first = addIns0.RawFirst();
            p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(4))
            {
                v = &PickValue(&addIns0, first, i);
                u50.push_back(v);
            }
            first = addIns0.RawFirst();
            p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(8))
            {
                v = &PickValue(&addIns0, first, i);
                u60.push_back(v);
            }
            ++i;
            off += 0x1d0;
        } while (i < addIns0.GetCount());
    }
}

static __forceinline void AuthorizeInstalledAddIn(ECBase::ECString &contentId)
{
    if (EclipseGame::Get())
    {
        ECBase::ECDynArray<AddInRecord> *addins = EclipseGame::Get()->GetAddInManager();
        for (unsigned j = 0; j < addins->GetCount(); ++j)
        {
            if ((*addins)[j].w1c.EqualsNoCase(contentId))
                (*addins)[j].b15f = true;
        }
    }
}

static __forceinline void ReadEntitlementStatus(TiXmlElement *root, int &status)
{
    TiXmlElement *head = root->FirstChildElement("head");
    if (head && !strcmp(head->Value(), "head"))
    {
        const TiXmlNode *title = head->FirstChild("title");
        if (title && title->ToElement())
        {
            ECBase::ECString value(title->ToElement()->GetText());
            status = value.WideToLongSigned();
        }
    }
}

static __forceinline void ReadOptionalEntitlementText(TiXmlElement *parent, const char *tag, ECBase::ECString &dest)
{
    const TiXmlNode *child = parent->FirstChild(tag);
    if (child && child->ToElement())
        dest = child->ToElement()->GetText();
}

// FUNCTION: 0x0049E6D0
void OfferManager::ParseEntitlementListResponse(const ECBase::ECString *xmlText)
{
    using ECBase::ECString;
    ECString list;
    unk94 = 404;
    TiXmlDocument doc("EntitlementListResponse");
    doc.Parse(xmlText->ToNarrow().c_str(), 0, TIXML_ENCODING_UNKNOWN);
    TiXmlElement *root = doc.FirstChildElement();
    if (!root)
    {
        ECString error(L"ParseEntitlementListResponse() not a valid xml response.");
    }
    else
    {
        ReadEntitlementStatus(root, unk94);
        if (!strcmp(root->Value(), "microContentList"))
        {
            bool changed = false;
            unk94 = 200;
            ECString separator("::");
            TiXmlElement *item = root->FirstChildElement("microContent");
            if (item)
            {
                do
                {
                    ECString id;
                    ECString version;
                    ECString bioware;
                    ECString module;
                    ECString key;
                    ECString contentId;
                    ECString url;
                    ECString image;
                    ECString title;
                    ECString rating;
                    ECString publisher;
                    ECString date;
                    ECString description;
                    ECString grant;
                    ECString size;
                    ECString gameVersion;
                    ECString filename;
                    int email = 0;
                    ECString banned;
                    id = item->Attribute("id");
                    version = item->Attribute("version");
                    module = item->Attribute("moduleId");
                    key = item->Attribute("key");
                    grant = item->Attribute("grantDate");
                    item->Attribute("emailUsedForRequest", &email);
                    bool emailUsed = email != 0;
                    banned = item->Attribute("banned");
                    int pos = id.Find(separator.c_str(), 0);
                    if (pos > -1)
                        contentId = id.Right(id.size() - pos - 2);
                    url = GetOfferXmlText(item->FirstChildElement("downloadUrl"));
                    const TiXmlNode *field = item->FirstChild("targetFileName");
                    if (field && field->ToElement())
                        filename = field->ToElement()->GetText();
                    else if (url.size())
                    {
                        ECString name;
                        name = url.CheckedSubstring(url.rfind(L"/") + 1, ECString::npos);
                        int query = name.Find(L"?", 0);
                        if (query > -1)
                            filename = name.CheckedSubstring(0u, query);
                        else
                            filename = name;
                    }
                    bool isBioWare = false;
                    TiXmlElement *addin = item->FirstChildElement("AddInItem");
                    if (addin)
                    {
                        bioware = addin->Attribute("BioWare");
                        if (bioware.size())
                        {
                            int numericValue = atoi(bioware.ToNarrow().c_str());
                            if (numericValue)
                                isBioWare = true;
                        }
                        title = GetOfferXmlText(addin->FirstChildElement("Title"));
                        description = GetOfferXmlText(addin->FirstChildElement("Description"));
                        rating = GetOfferXmlText(addin->FirstChildElement("Rating"));
                        publisher = GetOfferXmlText(addin->FirstChildElement("Publisher"));
                        size = GetOfferXmlText(addin->FirstChildElement("Size"));
                        DateTimeLocalization::FormatNumber(&size, &size, 2);
                        field = addin->FirstChild("Image");
                        if (field && field->ToElement())
                        {
                            image = field->ToElement()->GetText();
                            if (!image.size())
                                image.Assign(L"DefaultAddIn");
                        }
                        ReadOptionalEntitlementText(addin, "ReleaseDate", date);
                        ReadOptionalEntitlementText(addin, "GameVersion", gameVersion);
                    }
                    if (contentId.size() && version.size() && url.size() && filename.size())
                    {
                        Offer offer(contentId, version, url, &module, key, image, title, rating, publisher, date,
                                    description, grant, size, gameVersion, isBioWare, emailUsed, 1);
                        if (!list.size())
                            list = contentId;
                        else
                        {
                            list.append(", ");
                            list.append(contentId);
                        }
                        if (banned.size() && banned.WideToLongSigned())
                        {
                            if (EclipseGame::Get())
                                // The linker folded the banned-offer callback into Stub::NoOp_4.
                                EclipseGame::Get()->GetOnlineFeatures()->OnOfferBanned(&offer);
                            item = item->NextSiblingElement("microContent");
                            changed = true;
                            continue;
                        }
                        bool found = false;
                        for (unsigned i = 0; i < offers.InlineSize(); ++i)
                        {
                            if (static_cast<Offer *>(offers.At(i))->contentId.EqualsNoCase(contentId) &&
                                static_cast<Offer *>(offers.At(i))->moduleId == offer.moduleId)
                            {
                                static_cast<Offer *>(offers.At(i))->size = size;
                                static_cast<Offer *>(offers.At(i))->grantDate = grant;
                                found = true;
                                break;
                            }
                            if (static_cast<Offer *>(offers.At(i))->contentId.EqualsNoCase(contentId))
                            {
                                static_cast<Offer *>(offers.At(i))->moduleId = module.WideToLongSigned();
                                static_cast<Offer *>(offers.At(i))->emailUsedForRequest = 0;
                                static_cast<Offer *>(offers.At(i))->key = key;
                                static_cast<Offer *>(offers.At(i))->size = size;
                                static_cast<Offer *>(offers.At(i))->grantDate = grant;
                                found = true;
                                break;
                            }
                        }
                        if (!found)
                        {
                            changed = true;
                            offers.push_back(offer);
                        }
                        AuthorizeInstalledAddIn(contentId);
                    }
                    item = item->NextSiblingElement("microContent");
                } while (item);
                if (changed && EclipseGame::Get())
                    EclipseGame::Get()->GetOnlineFeatures()->LoadOrCreateProfile();
            }
        }
        if (EclipseGame::Get())
        {
            OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
            if (&online->dadm)
                online->dadm.RequestStoreOffersIfEnabled();
            online = EclipseGame::Get()->GetOnlineFeatures();
            if (online->contentManager)
                online->contentManager->RefreshPurchaseState();
        }
    }
    if (EclipseGame::Get())
    {
        ContentManager *content = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
        if (content)
        {
            content->field_0x1AC.Set(false);
            content->MarkStatusDirty();
            content->Refresh(0, 1);
        }
    }
    if (EclipseGame::Get())
        EclipseGame::Get()->GetOnlineFeatures()->addInChangesPending = true;
    if (!IsLogSuppressed() && EngineServices::Get())
        ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OfferManager.cpp", 0x8f8, 0x2e,
                   L"Entitlements received: %s.", list.c_str());
}

// From src/Online/0x0049F830_OfferManager_GetAddInUidsForModule.cpp
// FUNCTION: 0x0049F830
void OfferManager::GetAddInUidsForModule(ECBase::ECString *moduleName, bool stripSpaces,
                                         std::vector<ECBase::ECString> *outNames)
{
    ECBase::ECString lowerModule = moduleName->ToLowerAscii();
    for (unsigned i = 0; i < addIns0.GetCount(); ++i)
    {
        if (addIns0[i].offerType == 1 && addIns0[i].w54.ToLowerAscii() == lowerModule)
        {
            ECBase::ECString uid = addIns0[i].w38.ToLowerAscii();
            if (stripSpaces)
            {
                ReplaceAllStr(uid, " ", "");
            }
            if (uid.GetLength() != 0)
                outNames->push_back(uid);
        }
    }
}

// FUNCTION: 0x0049FAB0
void OfferManager::ClearSecondOffers()
{
    offers80.Clear(false);
}

// FUNCTION: 0x0049FAC0
void OfferManager::ClearOffers()
{
    offers.Clear(false);
}

// FUNCTION: 0x004A0010
bool AddInItem::ParseOfferFields(void *element)
{
    bool result = false;
    if (element)
    {
        TiXmlElement *root = (TiXmlElement *)element;
        w00 = OfferManager::GetOfferXmlText(root->FirstChildElement("Title")).Trim(s_trimChars);
        w1c = OfferManager::GetOfferXmlText(root->FirstChildElement("Description")).Trim(s_trimChars);
        wc4 = OfferManager::GetOfferXmlText(root->FirstChildElement("Rating")).Trim(s_trimChars);
        we0 = OfferManager::GetOfferXmlText(root->FirstChildElement("RatingDescription")).Trim(s_trimChars);
        wfc = OfferManager::GetOfferXmlText(root->FirstChildElement("URL")).Trim(s_trimChars);
        w168 = OfferManager::GetOfferXmlText(root->FirstChildElement("Publisher")).Trim(s_trimChars);
        w184 = OfferManager::GetOfferXmlText(root->FirstChildElement("Size")).Trim(s_trimChars);
        DateTimeLocalization::FormatNumber(&w184, &w184, 2);
        const TiXmlNode *node = root->FirstChild("Image");
        if (node && node->ToElement())
            w118 = ECBase::ECString(node->ToElement()->GetText()).Trim(s_trimChars);
        if (!w118.size())
            w118.Assign(L"DefaultAddIn");
        node = root->FirstChild("ReleaseDate");
        if (node && node->ToElement())
        {
            wa8 = ECBase::ECString(node->ToElement()->GetText()).Trim(s_trimChars);
            Online::ParseReleaseDate(wa8);
        }
        node = root->FirstChild("Version");
        if (node && node->ToElement())
            w70 = ECBase::ECString(node->ToElement()->GetText()).Trim(s_trimChars);
        node = root->FirstChild("GameVersion");
        if (node && node->ToElement())
            w8c = ECBase::ECString(node->ToElement()->GetText()).Trim(s_trimChars);
        node = root->FirstChild("Price");
        if (node && node->ToElement())
            price = ECBase::ECString(node->ToElement()->GetText()).WideToLongSigned();
        node = root->FirstChild("Type");
        if (node && node->ToElement())
            offerType = ECBase::ECString(node->ToElement()->GetText()).WideToLongSigned();
        TiXmlElement *list = root->FirstChildElement("PRCList");
        if (list)
            for (TiXmlElement *item = list->FirstChildElement("PRCItem"); item;
                 item = item->NextSiblingElement("PRCItem"))
            {
                TiXmlAttribute *attr = item->FirstAttribute();
                const char *value = item->Value();
                if (value && !strcmp(value, "PRCItem"))
                    ParsePRCItem(attr);
            }
        list = root->FirstChildElement("PrereqList");
        if (list)
            for (TiXmlElement *item = list->FirstChildElement("PrereqItem"); item;
                 item = item->NextSiblingElement("PrereqItem"))
            {
                TiXmlAttribute *attr = item->FirstAttribute();
                const char *value = item->Value();
                if (value && !strcmp(value, "PrereqItem"))
                    ParsePrereqItem(attr, item);
            }
        result = true;
    }
    return result;
}

// FUNCTION: 0x004A06C0 SmartData::StringToValue<short>

// FUNCTION: 0x004A0770 SmartData::ValueToString<short>

// FUNCTION: 0x004A1080
bool AddInItem::ParseXml(TiXmlElement *element)
{
    // Keep the null path explicit to reproduce VC8's register allocation.
    if (element == 0)
    {
        element = 0;
    }
    else
    {
        w38 = ECBase::ECString(element->Attribute("UID")).Trim(s_trimChars);
        w54 = ECBase::ECString(element->Attribute("ExtendedModuleUID")).Trim(s_trimChars);

        if (w54.size() == 0)
        {
            w54 = ECBase::ECString(element->Attribute("ExtendedModuleName")).Trim(s_trimChars);
            if (w54.size() == 0)
            {
                w54 = "single player";
            }
        }

        ECBase::ECString pr(element->Attribute("Priority"));
        if (pr.size() != 0)
        {
            priority = pr.WideToLongSigned();
        }
        pr = element->Attribute("Presentation");
        if (pr.size() != 0)
        {
            presentationFlags = pr.WideToLongSigned();
        }
        pr = element->Attribute("BioWare");
        if (pr.size() != 0)
        {
            isBioWare = pr.WideToLongSigned() != 0;
        }
    }
    ParseOfferFields(element);
    bool complete = IsComplete();
    return complete;
}

// FUNCTION: 0x004A1380
bool OfferManager::RequestWalletBalance()
{
    if (EclipseGame::Get() != 0)
    {
        unsigned char flag = EclipseGame::Get()->GetOnlineFeatures()->storeAvailable;
        if (flag != 0)
        {
            HttpManager *http = EclipseGame::Get()->GetOnlineFeatures()->httpManager;
            if (http != 0)
            {
                Online::HttpRequest req(0x15, true);
                http->QueueRequest(&req);
                if (!IsLogSuppressed())
                {
                    if (EngineServices::Get() != 0)
                    {
                        ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\OfferManager.cpp", 0x5d4, 0x2e,
                                   L"Wallet balance requested.");
                    }
                }
                OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
                if (f->contentManager != 0)
                {
                    f->contentManager->SetWalletBalance(-3);
                }
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x004A14B0
bool OfferManager::RequestPurchase(ECBase::ECDynArray<int> ids)
{
    if (!EclipseGame::Get() || ids.InlineSize() == 0 || !EclipseGame::Get()->GetOnlineFeatures()->storeAvailable)
        return false;

    HttpManager *manager = EclipseGame::Get()->GetOnlineFeatures()->httpManager;
    Online::HttpRequest request(0x16, true);
    ECBase::ECString products;
    for (unsigned i = 0; i < ids.InlineSize(); ++i)
    {
        if (EclipseGame::Get())
        {
            ECBase::ECString id(static_cast<long>(ids[i]), 0);
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414D45, 0x504F5043, &id, 0);
        }
        if (i != 0)
            products.append(1, L',');
        ECBase::ECString::Format(&products, L"%s%s%d", products.c_str(), L"OFB-DRGN:", ids[i]);
    }
    request.parameters[L"products"] = products;
    if (manager)
    {
        manager->QueueRequest(&request);
        if (!IsLogSuppressed() && EngineServices::Get())
        {
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OfferManager.cpp", 0x615, 0x2e,
                       L"Purchase request: %s.", products.c_str());
        }
        ECBase::ECString::Format(&products, L"products=%s", products.c_str());
        return true;
    }
    return false;
}

// FUNCTION: 0x004A1780
bool OfferManager::RequestEntitlements()
{
    if (EclipseGame::Get() != 0)
    {
        unsigned char on = EclipseGame::Get()->GetOnlineFeatures()->storeAvailable;
        if (on != 0)
        {
            HttpManager *mgr = EclipseGame::Get()->GetOnlineFeatures()->httpManager;
            Online::HttpRequest req(0x18, true);
            if (!IsLogSuppressed())
            {
                if (EngineServices::Get() != 0)
                {
                    ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\OfferManager.cpp", 0x674, 0x2e,
                               L"Entitlements requested.");
                }
            }
            if (mgr != 0)
            {
                mgr->QueueRequest(&req);
                ContentManager *cm = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
                if (cm != 0)
                {
                    cm->field_0x1AC.Set(1);
                }
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x004A18D0
void OfferManager::HandlePurchaseResponse(ECBase::ECString *response)
{
    bool success = false;
    unsigned int dialog = 0x615c8;
    {
        TiXmlDocument doc("PurchaseResponse");
        doc.Parse(response->ToNarrow().c_str(), 0, TIXML_ENCODING_UNKNOWN);
        TiXmlNode *err = doc.FirstChild("error");
        if (err && err->ToElement())
        {
            const char *text = err->ToElement()->GetText();
            if (text)
            {
                ECBase::ECString s(text);
                s = s.Trim(L"\n\t ");
                if (s.EqualsNoCase(L"0"))
                {
                    success = true;
                    dialog = 0x615c7;
                    if (!IsLogSuppressed())
                    {
                        if (EngineServices::Get() != 0)
                        {
                            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OfferManager.cpp", 0x769,
                                       0x2e, L"Purchase successful.");
                        }
                    }
                }
                else
                {
                    if (!IsLogSuppressed())
                    {
                        if (EngineServices::Get() != 0)
                        {
                            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OfferManager.cpp", 0x76d,
                                       0x2e, L"Purchase failed: %s.", s.c_str());
                        }
                    }
                }
            }
            if (!success)
            {
                TiXmlElement *failure = err->FirstChildElement("failure");
                if (failure)
                {
                    ECBase::ECString cause;
                    cause = failure->Attribute("cause");
                    if (cause.EqualsNoCase(L"INSUFFICIENT_BALANCE"))
                    {
                        dialog = 0x60ac8;
                    }
                }
            }
        }
        else
        {
            if (!IsLogSuppressed())
            {
                if (EngineServices::Get() != 0)
                {
                    ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OfferManager.cpp", 0x782, 0x2e,
                               L"Bad purchase response.");
                }
            }
        }
        if (g_clientExoApp && g_clientExoApp->guiSystem)
        {
            if (EclipseGame::Get() != 0)
            {
                ContentManager *cm = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
                PRCGUIShared *dialogContext = EclipseGame::Get()->GetOnlineFeatures()->prcGuiShared;
                if (cm && dialogContext)
                {
                    if (success)
                    {
                        cm->AddDownloadingContentForSelectedOffer();
                        OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
                        if (&f->dadm != 0)
                        {
                            f->dadm.RequestEntitlementRefresh();
                        }
                    }
                    if (g_clientExoApp)
                    {
                        IGUISystem *g = g_clientExoApp->guiSystem;
                        if (g)
                        {
                            g->CloseScene(0x3d);
                        }
                    }
                    dialogContext->ShowDialogBoxOk(dialog);
                }
            }
        }
        RequestWalletBalance();
    }
}

// FUNCTION: 0x004A1CA0
template <> inline ECBase::ECString SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    IntegerToECString(reinterpret_cast<int>(Get()), &result);
    return result;
}

// FUNCTION: 0x004A1D20 SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x004A1D60 SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetTextInto

// FUNCTION: 0x004A1D90 SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetText

// FUNCTION: 0x004A1EB0
void OfferManager::ProcessResponses(ECBase::ECDynArray<OnlineRec24> *r)
{
    if (r != 0)
    {
        for (unsigned int index = r->InlineSize() - 1; (int)index >= 0; index--)
        {
            switch ((*r)[index].id)
            {
            case 0x15:
                HandleWalletResponse(&static_cast<OnlineRec24 *>(r->At(index))->payload);
                break;
            case 0x16:
                HandlePurchaseResponse(&static_cast<OnlineRec24 *>(r->At(index))->payload);
                break;
            default:
                continue;
            case 0x18:
                ParseEntitlementListResponse(&static_cast<OnlineRec24 *>(r->At(index))->payload);
                break;
            case 0x19:
                break;
            }
            r->RemoveAt(index);
        }
    }
}

// FUNCTION: 0x004A25B0 ECBase::ECDynArray<AddInItem>::RemoveAt

// From src/Online/0x004A2850_OfferManager_ClearAddInItems.cpp
// FUNCTION: 0x004A2850
void OfferManager::ClearAddInItems()
{
    ClearContentLists();
    while (addIns0.GetCount() > 0)
    {
        if (addIns0.RawFirst() != 0)
        {
            unsigned int n = (unsigned int)(addIns0.RawLast() - addIns0.RawFirst());
            if (n != 0 && !(n > 0u))
            {
                _invalid_parameter_noinfo();
            }
        }
        addIns0.RemoveAt(0);
    }
}

// FUNCTION: 0x004A28B0 std::vector<AddInItem>::push_back

// FUNCTION: 0x004A29E0
template <> void ECBase::ECDynArray<AddInItem>::Clear(bool release)
{
    if (release)
    {
        this->clear();
        std::vector<AddInItem>().swap(*this);
    }
    else if (this->InlineSize() != 0)
    {
        this->resize(0);
    }
}

// FUNCTION: 0x004A2AE0
OfferManager::~OfferManager()
{
    ClearAddInItems();
    addIns.Clear(false);
}

// FUNCTION: 0x004A2BA0
void OfferManager::ReleaseAllOfferSources()
{
    ECBase::ECString locale;
    ECBase::ECString quality("high");
    if (g_ClientOptions != 0)
    {
        locale = *g_ClientOptions->attr118.GetValueAddress();
        if (g_ClientOptions->texturePack.Get() != 2)
        {
            quality = "medium";
        }
    }
    int n = addIns0.size();
    if (n - 1 >= 0)
    {
        int i = n - 1;
        do
        {
            ReleaseOfferSource(AtIndex(addIns0, i).w38);
            ECBase::ECString name = AtIndex(addIns0, i).w38.ToLowerAscii();
            ReplaceAllStr(name, " ", "");
            ECBase::ECString tlk = name + L"_c";
            if (AtIndex(addIns0, i).offerType == 2 || AtIndex(addIns0, i).offerType == 1)
            {
                if (AtIndex(addIns0, i).coreMounted)
                {
                    g_tlkTable->UnloadFile(tlk);
                    ECBase::ECString path = AtIndex(addIns0, i).w38 + L"\\" + "core";
                    ReleaseOfferSource(path + FindAlias("CAMP_OVERRIDE"));
                    ReleaseOfferSource(path + FindAlias("CAMP_PATCH"));
                    ReleaseOfferSource(path + FindAlias("CAMP_LOCALE") + locale + L"\\");
                    ReleaseOfferSource(path + FindAlias("CAMP_AUDIO_VO"));
                    ReleaseOfferSource(path + FindAlias("CAMP_AUDIO_SOUND"));
                    ReleaseOfferSource(path + FindAlias("CAMP_ENV"));
                    ReleaseOfferSource(path + FindAlias("CAMP_DATA"));
                    ReleaseOfferSource(path + L"\\");
                }
                if (AtIndex(addIns0, i).moduleMounted)
                {
                    g_tlkTable->UnloadFile(name);
                    ECBase::ECString path = AtIndex(addIns0, i).w38 + L"\\" + "module";
                    ReleaseOfferSource(path + FindAlias("CAMP_OVERRIDE"));
                    ReleaseOfferSource(path + FindAlias("CAMP_PATCH"));
                    ReleaseOfferSource(path + FindAlias("CAMP_LOCALE") + locale + L"\\");
                    ReleaseOfferSource(path + FindAlias("CAMP_AUDIO_VO"));
                    ReleaseOfferSource(path + FindAlias("CAMP_AUDIO_SOUND"));
                    ReleaseOfferSource(path + FindAlias("CAMP_ENV"));
                    ReleaseOfferSource(path + FindAlias("CAMP_DATA"));
                    ReleaseOfferSource(path + L"\\");
                }
                if (AtIndex(addIns0, i).offerSourceMounted)
                {
                    ReleaseOfferSource(AtIndex(addIns0, i).w38 + L"\\");
                }
            }
            else if (AtIndex(addIns0, i).offerType == 0)
            {
                if (AtIndex(addIns0, i).coreMounted)
                {
                    g_tlkTable->UnloadFile(tlk);
                    ReleaseOfferSource(((AddInItem *)addIns0.At(i))->w38);
                }
            }
            ECBase::ECString base(L"core");
            base = base + "\\" + L"textures" + "\\";
            ReleaseOfferSource(AtIndex(addIns0, i).w38 + "\\" + base + L"patch_" + quality);
            ReleaseOfferSource(AtIndex(addIns0, i).w38 + "\\" + base + quality);
            AtIndex(addIns0, i).textureQuality = 0;
        } while (--i >= 0);
    }
    ClearAddInItems();
    addIns2.Clear(false);
    addIns.Clear(false);
    sourcesReleased = 1;
}

__declspec(noinline) ECBase::ECDynArray<AddInItem *> *OfferManager::GetU30()
{
    return &u30;
}

float DAT_00c2b088 = std::numeric_limits<float>::infinity();

double DAT_00c2b080 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00ACE980 `dynamic initializer for 'DAT_00c2b088''

// FUNCTION: 0x00ACE990 `dynamic initializer for 'DAT_00c2b080''

// FUNCTION: 0x00ACE9A0 `dynamic initializer for 'DAT_00c2b0a8''
// FUNCTION: 0x00AD5600 `dynamic atexit destructor for 'DAT_00c2b0a8''
ECBase::ECString DAT_00c2b0a8(L"paperdoll");

// FUNCTION: 0x00ACE9C0 `dynamic initializer for 'DAT_00c2b08c''
// FUNCTION: 0x00AD5610 `dynamic atexit destructor for 'DAT_00c2b08c''
ECBase::ECString DAT_00c2b08c(L"player");

// From src/Online/0x004A3CC0_OfferManager_SnapshotAddInItems.cpp
// FUNCTION: 0x004A3CC0
void OfferManager::SnapshotAddInItems()
{
    addIns.Clear(false);
    std::vector<AddInItem> &list = addIns;

    for (unsigned int i = 0; i < addIns0.GetCount(); ++i)
    {
        AddInItem *v;
        if (addIns0.RawFirst() == 0 || i >= addIns0.InlineSize())
            v = &ECBase::ECDynArray<AddInItem>::s_default;
        else
            v = (AddInItem *volatile &)addIns0.RawFirstRef() + i;
        list.push_back(*v);
    }
}

// FUNCTION: 0x004A3D40
bool OfferManager::LoadOffers()
{
    bool loaded = false;
    offersLoaded = 0;
    ECBase::ECDynArray<OfferTag> tags(0);
    for (unsigned int i = 0; i < addIns0.GetCount(); ++i)
    {
        OfferTag tag;
        tag.name = addIns0[i].w38;
        tag.coreSourcesRegistered = addIns0[i].coreMounted;
        tag.moduleSourcesMounted = addIns0[i].moduleMounted;
        tag.offerRootRegistered = addIns0[i].offerSourceMounted;
        tag.detailsViewed = addIns0[i].hasBeenSeen;
        tag.appliedTextureQuality = addIns0[i].textureQuality;
        tags.push_back(tag);
    }

    ECBase::ECString path =
        ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"OPTIONS")) + L"offers.xml";
    TiXmlDocument doc;
    FILE *fp = _wfopen(path.c_str(), L"rb");
    if (fp != 0)
    {
        loaded = doc.LoadFile(fp, TIXML_ENCODING_UNKNOWN);
        fclose(fp);
    }

    if (EclipseGame::Get() != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures();
    }

    if (loaded)
    {
        TiXmlElement *root = doc.FirstChildElement();
        if (root == 0 || strcmp(root->Value(), "OfferList") != 0)
        {
            ECBase::ECString err(L"LoadOffers() not a valid Offers.xml file. Must "
                                 L"begin with OfferList element.");
            return false;
        }
        ECBase::ECString unusedStr;
        const TiXmlElement *elem = root->FirstChildElement("OfferItem");
        while (elem != 0)
        {
            AddInItem item;
            if (item.ParseXml(const_cast<TiXmlElement *>(elem->ToElement())))
            {
                addIns0.push_back(item);
            }
            else
            {
                addIns2.push_back(item);
            }
            elem = elem->NextSiblingElement("OfferItem");
        }
    }
    else
    {
        if (!IsLogSuppressed() && EngineServices::Get() != 0)
        {
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OfferManager.cpp", 0x3aa, 0x2e,
                       L"LoadOffers() : Unable to read file '%s'!", path.c_str());
        }
    }

    std::sort(addIns0.begin(), addIns0.end(), AddInItemPriorityLess());

    int priority = 200000;
    for (int i = static_cast<int>(addIns0.InlineSize()) - 1; i >= 0; --i)
    {
        for (int j = static_cast<int>(tags.InlineSize()) - 1; j >= 0; --j)
        {
            if (addIns0[i].w38.EqualsNoCase(tags[j].name))
            {
                addIns0[i].coreMounted = tags[j].coreSourcesRegistered;
                addIns0[i].moduleMounted = tags[j].moduleSourcesMounted;
                addIns0[i].offerSourceMounted = tags[j].offerRootRegistered;
                addIns0[i].hasBeenSeen = tags[j].detailsViewed;
                addIns0[i].textureQuality = tags[j].appliedTextureQuality;
                tags.RemoveAt(j);
                break;
            }
        }
        if (addIns0[i].offerSourceMounted == 0)
        {
            if (!ECResMan::Manager()->AddSource(&(ECBase::ECString(L"OFFERS:") + addIns0[i].w38 + L"\\"), 0, priority,
                                                0, 0, 0, 0))
            {
                ECResMan::Manager()->AddSource(&(ECBase::ECString(L"BUILD_OFFERS:") + addIns0[i].w38 + L"\\"), 0,
                                               priority, 0, 0, 0, 0);
            }
            addIns0[i].offerSourceMounted = 1;
            ResolveAddInImage(i);
        }
        priority -= 7;
        addIns0[i].CheckGameVersion();
    }

    BuildPresentationLists();
    RegisterAddInSources();
    offersLoaded = 1;
    return loaded;
}

// From src/Online/0x004A48A0_OfferManager_ReloadOffers.cpp
// FUNCTION: 0x004A48A0
void OfferManager::ReloadOffers()
{
    ClearContentLists();
    ClearAddInItems();
    LoadOffers();
}

// FUNCTION: 0x004A48C0
OfferManager::OfferManager() : addIns0(0), addIns(0), addIns2(0), u30(0), u40(0), u50(0), u60(0), offers(0), offers80(0)
{
    offersLoaded = 0;
    LoadOffers();
    SnapshotAddInItems();
    addInTelemetryPending = 0;
    offerAlertPending = 0;
    sourcesReleased = 0;
    unk9A = 0;
}
