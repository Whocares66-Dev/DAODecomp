#include "OfferManager.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "Notifications.h"
#include <intrin.h>
#include "ECResMan/ResMan.h"

template<> void* ECBase::ECDynArray<AddInItem>::At(unsigned int);

template<> void std::vector<AddInItem>::push_back(const AddInItem& value);

class OnlineFeatures {
public:
    void SendOnlineTelemetry(unsigned int a, unsigned int b, const ECBase::ECString& s, int c);
};


// From src/Online/0x0049B310_OfferManager_Update.cpp

extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)

__forceinline AddInItem& PickElem(ECBase::ECDynArray<AddInItem>* a, AddInItem* first, unsigned int i) {
    if (i < (first == 0 ? 0 : (unsigned int)(a->RawLast() - first))) {
        _ReadBarrier();
        return first[i];
    }
    return ECBase::ECDynArray<AddInItem>::s_default;
}
__forceinline AddInItem& PickValue(ECBase::ECDynArray<AddInItem>* a, AddInItem* first, unsigned int i) {
    if (i < (first == 0 ? 0 : (unsigned int)(a->RawLast() - first))) {
        _ReadBarrier();
        return a->RawFirst()[i];
    }
    return ECBase::ECDynArray<AddInItem>::s_default;
}

// From src/Online/0x00497A30_OfferManager_ReleaseOfferSource.cpp

template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString&);

static __forceinline void ReplaceAllStr(ECBase::ECString& s, const ECBase::ECString& from, const ECBase::ECString& to)
{
    s.ReplaceAll(const_cast<ECBase::ECString*>(&from), const_cast<ECBase::ECString*>(&to));
}

// FUNCTION: 0x00497A30
bool OfferManager::ReleaseOfferSource(const ECBase::ECString& name)
{
    if (!ECResMan::Manager()->ReleaseSource(ECBase::ECString(L"OFFERS:") + name)) {
        return false;
    }
    if (!ECResMan::Manager()->ReleaseSource(ECBase::ECString(L"BUILD_OFFERS:") + name)) {
        return false;
    }
    _ReadWriteBarrier();
    return true;
}

// From src/Online/0x00498DC0_OfferManager_ApplyTextureQuality.cpp
// FUNCTION: 0x00498DC0
void OfferManager::ApplyTextureQuality(int quality)
{
    if (unk99) {
        ECBase::ECString current, previous;
        int value;
        switch (quality) {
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
        for (int i = count - 1; i >= 0; --i) {
            if (addIns0[i].unk1ac != value && addIns0[i].unk1a8) {
                switch (addIns0[i].unk138) {
                case 0: {
                    ECBase::ECString base(L"core");
                    base = base + "\\" + L"textures" + "\\";
                    ReleaseOfferSource(static_cast<AddInItem*>(addIns0.At(i))->w38 + "\\" + base + L"patch_" + previous);
                    ReleaseOfferSource(static_cast<AddInItem*>(addIns0.At(i))->w38 + "\\" + base + previous);
                    AddOfferSource(&static_cast<AddInItem*>(addIns0.At(i))->w38, &(base + current + L"\\"), 0x30d3d, true);
                    AddOfferSource(&static_cast<AddInItem*>(addIns0.At(i))->w38, &(base + L"patch_" + current + L"\\"), 0x30d3d, true);
                    static_cast<AddInItem*>(addIns0.At(i))->unk1ac = value;
                } break;
                case 1:
                case 2: {
                    ECBase::ECString base(L"core");
                    base = base + "\\" + L"textures" + "\\";
                    ReleaseOfferSource(static_cast<AddInItem*>(addIns0.At(i))->w38 + "\\" + base + L"patch_" + previous);
                    ReleaseOfferSource(static_cast<AddInItem*>(addIns0.At(i))->w38 + "\\" + base + previous);
                    AddOfferSource(&static_cast<AddInItem*>(addIns0.At(i))->w38, &(base + current + L"\\"), 0x30d3d, true);
                    AddOfferSource(&static_cast<AddInItem*>(addIns0.At(i))->w38, &(base + L"patch_" + current + L"\\"), 0x30d3d, true);
                    static_cast<AddInItem*>(addIns0.At(i))->unk1ac = value;
                } break;
                }
            }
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
    notFound = !ECResMan::Manager()->HasResource(&(static_cast<AddInItem*>(addIns0.At(index))->w118 + L".dds"));
    if (!notFound)
        return;
    notFound = !ECResMan::Manager()->HasResource(&(static_cast<AddInItem*>(addIns0.At(index))->w118 + L".png"));
    if (!notFound)
        return;
    static_cast<AddInItem*>(addIns0.At(index))->w118.Assign(L"DefaultAddIn");
}

// FUNCTION: 0x0049B310
void OfferManager::Update()
{
    if (unk98 != 0) {
        return;
    }
    if (unk90 != 0) {
        unk90 = 0;
        SendAddInTelemetry();
    }
    if (unk91 != 0 && g_clientExoApp != 0) {
        if (g_clientExoApp->GetGameMode() == 0) {
            if (g_clientExoApp->GetParty() != 0) {
                CCParty* p = g_clientExoApp->GetParty();
                (&p->notifications)->AddOfferAlert();
                unk91 = 0;
                if (EclipseGame::Get() != 0) {
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x504e4f54, "offer", 0);
                }
            }
        }
    }
}

// From src/Online/0x0049E4C0_OfferManager_BuildPresentationLists.cpp
// FUNCTION: 0x0049E4C0
void OfferManager::BuildPresentationLists()
{
    unsigned int v;
    unsigned int i = 0;
    if (addIns0.GetCount() > 0) {
        int off = 0;
        do {
            AddInItem* first = addIns0.RawFirst();
            const AddInItem* p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(1)) {
                v = (unsigned int)&PickValue(&addIns0, first, i);
                u30.push_back(v);
            }
            first = addIns0.RawFirst();
            p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(2)) {
                v = (unsigned int)&PickValue(&addIns0, first, i);
                u40.push_back(v);
            }
            first = addIns0.RawFirst();
            p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(4)) {
                v = (unsigned int)&PickValue(&addIns0, first, i);
                u50.push_back(v);
            }
            first = addIns0.RawFirst();
            p = &PickElem(&addIns0, first, i);
            if (p->HasFlag(8)) {
                v = (unsigned int)&PickValue(&addIns0, first, i);
                u60.push_back(v);
            }
            ++i;
            off += 0x1d0;
        } while (i < addIns0.GetCount());
    }
}

// From src/Online/0x0049F830_OfferManager_GetAddInUidsForModule.cpp
// FUNCTION: 0x0049F830
void OfferManager::GetAddInUidsForModule(ECBase::ECString* moduleName, bool stripSpaces, std::vector<ECBase::ECString>* outNames)
{
    ECBase::ECString lowerModule = moduleName->ToLowerAscii();
    for (unsigned i = 0; i < addIns0.GetCount(); ++i) {
        if (addIns0[i].unk138 == 1 && addIns0[i].w54.ToLowerAscii() == lowerModule) {
            ECBase::ECString uid = addIns0[i].w38.ToLowerAscii();
            if (stripSpaces) {
                ReplaceAllStr(uid, " ", "");
            }
            if (uid.GetLength() != 0)
                outNames->push_back(uid);
        }
    }
}

// From src/Online/0x004A2850_OfferManager_ClearAddInItems.cpp
// FUNCTION: 0x004A2850
void OfferManager::ClearAddInItems()
{
    ClearContentLists();
    while (addIns0.GetCount() > 0) {
        if (addIns0.RawFirst() != 0) {
            unsigned int n = (unsigned int)(addIns0.RawLast() - addIns0.RawFirst());
            if (n != 0 && !(n > 0u)) {
                _invalid_parameter_noinfo();
            }
        }
        addIns0.RemoveAt(0);
    }
}

// From src/Online/0x004A3CC0_OfferManager_SnapshotAddInItems.cpp
// FUNCTION: 0x004A3CC0
void OfferManager::SnapshotAddInItems()
{
    std::vector<AddInItem>* list = &addIns;
    reinterpret_cast<ECBase::ECDynArray<AddInItem>*>(list)->Clear(false);

    for (unsigned int i = 0; i < addIns0.GetCount(); ++i) {
        AddInItem* v;
        if (addIns0.RawFirst() == 0 || i >= addIns0.InlineSize())
            v = &ECBase::ECDynArray<AddInItem>::s_default;
        else
            v = (AddInItem* volatile&)addIns0.RawFirstRef() + i;
        list->push_back(*v);
    }
}

// From src/Online/0x004A48A0_OfferManager_ReloadOffers.cpp
// FUNCTION: 0x004A48A0
void OfferManager::ReloadOffers()
{
    ClearContentLists();
    ClearAddInItems();
    LoadOffers();
}
