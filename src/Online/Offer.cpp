#include "Offer.h"
#include "ATL/CW2AEX.h"
#include <string>
#include "ECBase/ECString.h"
#include <windows.h>

template <> std::basic_string<wchar_t>::basic_string();

template <> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t> &);

template <> std::basic_string<wchar_t>::~basic_string();

template <> std::basic_string<wchar_t> &std::basic_string<wchar_t>::operator=(const std::basic_string<wchar_t> &);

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
    unk172 = other.unk172;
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
    unk172 = other.unk172;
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
    unk172 = p17;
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

class CClientExoApp
{
  public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem *guiSystem;
};
extern CClientExoApp *g_clientExoApp;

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
int FUN_00A1D750(void *a, void (*cb)(void *, int, void *, void *), void *c);
void FUN_00A1D890(int a, void *b, void *c);
void FUN_00A1D8D0(int a, void *b, void *c);

class Core
{
  public:
    template <class T> void VectorClear(char c);
};

class LockerManager
{
  public:
    int unk0;
    int unk4;
    void *name8;
    char pad0c[0x0c];
    int unk18;
    int unk1c;
    int unk20;
    char pad24[0x40];
    char pad64[0x80];
    char pad_e4[0x8e4 - 0xe4];
    int unk8e4;
    char pad8e8[0x29a4 - 0x8e8];
    Core list29a4;
    char pad29a5[0x0f];
    bool flag29b4;
    bool flag29b5;

    bool Connect();
    static void __cdecl StaticLockerCallback(void *handle, int event, void *fileName, void *locker);
};

#pragma inline_depth(1)
// FUNCTION: 0x004970A0
bool LockerManager::Connect()
{
    char buf[100];
    if (unk20 != 0)
    {
        return false;
    }
    if (!(unk18 != 0 && (unsigned)unk18 <= 0x100 && FUN_0041E250() != 0 && FUN_0041E250()->vf48() != 0 &&
          AS(FUN_0041E250()->vf48())->vf28() != 0 && FUN_0041E250()->vf54() != 0))
    {
        GUI::DragonAgeGUISystem *gs = g_clientExoApp->guiSystem;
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
    strncpy(pad64, (char *)AS(FUN_0041E260()->vf68()), 0x80);
    strncpy(pad24, name, 0x40);
    void *pv;
    if ((unsigned)unk1c >= 8)
    {
        pv = name8;
    }
    else
    {
        pv = (void *)&name8;
    }
    ATL::CW2AEX<128> conv(static_cast<const wchar_t *>(pv));
    int h = FUN_00A1D750(conv.m_psz, StaticLockerCallback, &unk20);
    unk20 = h;
    unk8e4 = -1;
    FUN_00A1D890(h, pad64, pad24);
    list29a4.VectorClear<void *>(0);
    flag29b4 = false;
    flag29b5 = false;
    FUN_00A1D8D0(unk20, pad24, buf);
    return true;
}
