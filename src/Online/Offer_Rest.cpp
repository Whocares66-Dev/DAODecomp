#include "Offer.h"
#include "ATL/CW2AEX.h"
#include <string>
#include "ECBase/ECString.h"
#include <windows.h>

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

// From src/Online/0x004970A0_LockerManager_Connect.cpp
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <ECBase/ECString.h>
#include "GUI/DragonAgeGUISystem.h"
#define LOCSTRING_DTOR
#include <PopupData.h>
#include "LockerManager.h"
#include "CClientExoApp.h"
#pragma inline_depth(0)
__forceinline LocString::~LocString()
{
}
#pragma inline_depth(255)

// Character storage preserves the original /GS local ordering.
class PopupStorage
{
  public:
    char storage[sizeof(PopupData)];
    __forceinline PopupStorage()
    {
        ((PopupData *)storage)->PopupData::PopupData();
    }
    __forceinline ~PopupStorage()
    {
        ((PopupData *)storage)->~PopupData();
    }
};

// The wide input and the call to CW2AEX::Init identify the conversion direction.
// FUNCTION: 0x00479760 ATL::CW2AEX<128>::CW2AEX
template __declspec(noinline) ATL::CW2AEX<128>::CW2AEX(const wchar_t *);

class VObj
{
  public:
    virtual void *vf00();
    virtual void *vf04();
    virtual void *vf08();
    virtual void *vf0C();
    virtual void *vf10();
    virtual void *vf14();
    virtual void *vf18();
    virtual void *vf1C();
    virtual void *vf20();
    virtual void *vf24();
    virtual void *vf28();
    virtual void *vf2C();
    virtual void *vf30();
    virtual void *vf34();
    virtual void *vf38();
    virtual void *vf3C();
    virtual void *vf40();
    virtual void *vf44();
    virtual void *vf48();
    virtual void *vf4C();
    virtual void *vf50();
    virtual void *vf54();
    virtual void *vf58();
    virtual void *vf5C();
    virtual void *vf60();
    virtual void *vf64();
    virtual void *vf68();
    void FUN_0041E010(void *buf);
};

#define AS(p) ((VObj *)(p))

VObj *FUN_0041E250();
VObj *FUN_0041E260();
namespace DirtySDK
{
struct LockerApiRef;
struct LockerFile;
LockerApiRef *FUN_00A1D750(const char *name, void(__cdecl *callback)(LockerApiRef *, int, LockerFile *, void *),
                           void *userdata);
void FUN_00A1D890(LockerApiRef *record, const char *first, const char *second);
void FUN_00A1D8D0(LockerApiRef *p, const char *persona, const char *game);
} // namespace DirtySDK

#pragma inline_depth(1)
// FUNCTION: 0x004970A0
bool LockerManager::Connect()
{
    char buf[100];
    if (lockerApi != 0)
    {
        return false;
    }
    if (!(wname4.size() != 0 && wname4.size() <= 0x100 && FUN_0041E250() != 0 && FUN_0041E250()->vf48() != 0 &&
          AS(FUN_0041E250()->vf48())->vf28() != 0 && FUN_0041E250()->vf54() != 0))
    {
        GUI::DragonAgeGUISystem *gs = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            ECBase::ECString msg(*(ECBase::ECString *)LocString(0x5fe95).GetText());
            PopupStorage popupStorage;
            PopupData &pd = *(PopupData *)popupStorage.storage;
            pd.first.AssignText(msg);
            *(unsigned char *)&pd.pad138 = false;
            pd.locs28[0].SetStringId(0x4f76b);
            ((ECBase::ECString &)pd.slots[0]).Assign(L"GUI.DialogBoxClosed");
            gs->ShowPopup(&pd);
        }
        return false;
    }
    char *name = (char *)AS(AS(FUN_0041E250()->vf48())->vf28())->vf04();
    AS(FUN_0041E250()->vf54())->FUN_0041E010(buf);
    strncpy(host64, (char *)AS(FUN_0041E260()->vf68()), 0x80);
    strncpy(name24, name, 0x40);
    void *pv;
    if (wname4.capacity() >= 8)
    {
        pv = *(void **)((char *)&wname4 + 4);
    }
    else
    {
        pv = (char *)&wname4 + 4;
    }
    ATL::CW2AEX<128> conv(static_cast<const wchar_t *>(pv));
    DirtySDK::LockerApiRef *h = DirtySDK::FUN_00A1D750(
        conv.m_psz,
        reinterpret_cast<void(__cdecl *)(DirtySDK::LockerApiRef *, int, DirtySDK::LockerFile *, void *)>(
            StaticLockerCallback),
        &lockerApi);
    lockerApi = reinterpret_cast<int>(h);
    unk8e4 = -1;
    DirtySDK::FUN_00A1D890(h, host64, name24);
    deleteQueue.Clear(false);
    directoryReceived = false;
    cleanupQueued = false;
    DirtySDK::FUN_00A1D8D0(reinterpret_cast<DirtySDK::LockerApiRef *>(lockerApi), name24, buf);
    return true;
}
