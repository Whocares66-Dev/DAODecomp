// The original translation unit of the object 0x00497360..0x004980A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Offer.h"
#include "ATL/CW2AEX.h"
#include <string>
#include "ECBase/ECString.h"
#include <windows.h>
#include <stdio.h>
#include <time.h>
#include "AddInItem.h"
#include <tinyxml.h>
#include "AddInItemPriorityLess.h"
#include "DateTimeLocalization.h"
#include "EclipseGame.h"
#include "OfferManager.h"
#include "dao_vc8_intrin.h"
#include <stddef.h>
#pragma intrinsic(_ReadWriteBarrier)

namespace Online
{
void __cdecl ParseReleaseDate(ECBase::ECString &);

}

namespace
{
typedef AddInItem StdLayoutClass0;

typedef char StdOffset0_w00[offsetof(StdLayoutClass0, w00) == 0x0 ? 1 : -1];

typedef char StdOffset0_w1c[offsetof(StdLayoutClass0, w1c) == 0x1C ? 1 : -1];

typedef char StdOffset0_w118[offsetof(StdLayoutClass0, w118) == 0x118 ? 1 : -1];

typedef char StdOffset0_presentationFlags[offsetof(StdLayoutClass0, presentationFlags) == 0x134 ? 1 : -1];

typedef char StdOffset0_value148[offsetof(StdLayoutClass0, value148) == 0x148 ? 1 : -1];

typedef char StdOffset0_w14c[offsetof(StdLayoutClass0, w14c) == 0x14C ? 1 : -1];

typedef char StdOffset0_itemFlags[offsetof(StdLayoutClass0, itemFlags) == 0x1A0 ? 1 : -1];

typedef char StdOffset0_textureQuality[offsetof(StdLayoutClass0, textureQuality) == 0x1AC ? 1 : -1];

typedef char StdOffset0_v1b0[offsetof(StdLayoutClass0, v1b0) == 0x1B0 ? 1 : -1];

typedef char StdOffset0_v1c0[offsetof(StdLayoutClass0, v1c0) == 0x1C0 ? 1 : -1];

typedef char StdSize0[sizeof(StdLayoutClass0) == 0x1D0 ? 1 : -1];

typedef char StdSizePrereq[sizeof(PrereqItem) == 0x40 ? 1 : -1];

typedef char StdSizePRC[sizeof(PRCItem) == 0x20 ? 1 : -1];

} // namespace

#include "IGUISystem.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "Notifications.h"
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

template <> __forceinline ECBase::ECDynArray<OfferTag>::ECDynArray(unsigned int count) : std::vector<OfferTag>(count)
{
}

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

// From src/Online/0x00497360_Offer_Offer.cpp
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
