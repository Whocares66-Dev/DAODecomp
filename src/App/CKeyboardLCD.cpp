#include "CEzLcd.h"
#include "Stub.h"
// This unit calls the game's out-of-line VC8 wide-string destructor.
template <> std::basic_string<wchar_t>::~basic_string();
#include "CreatureProperty.h"
#include "CreatureProperties.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "CCParty.h"
#include <xutility>
// The VC8 SDK supplies the string layout used by LocString in this unit.
#include "CKeyboardLCD.h"

int _vswprintf_s(wchar_t *buffer, size_t sizeOfBuffer, const wchar_t *format, va_list argptr);

// The exe inlines the property lookups (CreatureProperties::GetTotal 0x00643...
// / GetCurrent 0x006437A0) here.
typedef ECBase::ECDynArray<CreatureProperty *> PropArray;
// SmartData::Attribute<>::Get as the exe's one-line out-of-line copy
// (0x00403C70: lea eax, [ecx+0xC]); the real Get returns by value.
template <class T> class NameAttr
{
  public:
    int pad0[3];
    T value;
    T *Get();
};
template <class T> T *NameAttr<T>::Get()
{
    return &value;
}

static __forceinline CreatureProperty **PropPtr(PropArray &a, unsigned int index)
{
    if (index < a.size())
        return &a.CheckedAt(index);
    return &PropArray::s_default;
}
static __forceinline float PropTotal(CreatureProperties &p, unsigned int id)
{
    if (id < 1000 && id < p.size() && *PropPtr(p, id))
    {
        return (*p.GetProperty(id))->GetTotal();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < p.heroicProperties.size() &&
             *((CreatureProperties *)&p.heroicProperties)->GetProperty(id - 1000))
    {
        return (*((CreatureProperties *)&p.heroicProperties)->GetProperty(id - 1000))->GetTotal();
    }
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.size() &&
             *PropPtr(CreatureProperties::s_partyProperties, id - 2000))
    {
        return (*((CreatureProperties *)&CreatureProperties::s_partyProperties)->GetProperty(id - 2000))->GetTotal();
    }
    return 0.0f;
}
static __forceinline float PropCurrent(CreatureProperties &p, unsigned int id)
{
    if (id < 1000 && id < p.size() && *PropPtr(p, id))
    {
        return (*p.GetProperty(id))->GetCurrent();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < p.heroicProperties.size() &&
             *((CreatureProperties *)&p.heroicProperties)->GetProperty(id - 1000))
    {
        return (*((CreatureProperties *)&p.heroicProperties)->GetProperty(id - 1000))->GetCurrent();
    }
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.size() &&
             *PropPtr(CreatureProperties::s_partyProperties, id - 2000))
    {
        return (*((CreatureProperties *)&CreatureProperties::s_partyProperties)->GetProperty(id - 2000))->GetCurrent();
    }
    return 0.0f;
}

__forceinline const wchar_t *NameText(const LocString *name)
{
    ECBase::ECString *str = ((LocString *)name)->GetText();
    return (const wchar_t *)(*(unsigned int *)((char *)str + 0x18) >= 8 ? *(wchar_t **)((char *)str + 4)
                                                                        : (wchar_t *)((char *)str + 4));
}

extern int DAT_00adef14;

// From src/App/0x006C9760_CKeyboardLCD_CKeyboardLCD.cpp
// FUNCTION: 0x006C9760
CKeyboardLCD::CKeyboardLCD()
{
    characterUpdateElapsedSeconds = 0.0f;
    lcd = 0;
    leftStatBitmap = 0;
    rightStatBitmap = 0;
    firstPageBitmap = 0;
}

// From src/App/0x006C9780_CKeyboardLCD_CKeyboardLCD.cpp
// FUNCTION: 0x006C9780
CKeyboardLCD::~CKeyboardLCD()
{
    DeleteObject(leftStatBitmap);
    DeleteObject(rightStatBitmap);
    DeleteObject(firstPageBitmap);
}

// From src/App/0x006C97B0_CKeyboardLCD_Refresh.cpp
// FUNCTION: 0x006C97B0
void CKeyboardLCD::Refresh()
{
    if (lcd != 0)
    {
        lcd->FUN_008978D0(0);
        lcd->Update();
        return;
    }
}

// From src/App/0x006C97D0_CKeyboardLCD_FormatText.cpp
// FUNCTION: 0x006C97D0
void CKeyboardLCD::FormatText(wchar_t *buffer, const wchar_t *format, ...)
{
    va_list args;
    va_start(args, format);
    _vswprintf_s(buffer, 0x100, format, args);
}

// From src/App/0x006C97F0_CKeyboardLCD_Initialize.cpp
// FUNCTION: 0x006C97F0
void CKeyboardLCD::Initialize()
{
    CEzLcd *old = lcd;
    if (old != 0)
    {
        delete old;
        lcd = 0;
    }
    lcd = new CEzLcd();
    if (lcd == 0)
    {
        return;
    }
    LocString local(0x295d5);
    void *t = local.GetText();
    int iVar4;
    if (*(unsigned int *)((char *)t + 0x18) >= 8)
    {
        iVar4 = *(int *)((char *)t + 4);
    }
    else
    {
        iVar4 = (int)t + 4;
    }
    iVar4 = lcd->Initialize((const wchar_t *)iVar4, 0, 0, 0, 0xa0, 0x2b);
    if (iVar4 == 0 && (lcd->FUN_008974F0(1), lcd->IsConnected()))
    {
        lcd->SetAsLCDForegroundApp(1);
        EclipseGame *g = EclipseGame::Get();
        HINSTANCE hInstance = *(HINSTANCE *)(*(int *)((char *)g + 0xc8) + 0x44);
        lcd->ModifyControlsOnPage(0);
        firstPageBitmap = LoadBitmapW(hInstance, (LPCWSTR)0x70);
        firstPageBitmapControl = lcd->AddBitmap();
        lcd->SetBitmap(firstPageBitmapControl, reinterpret_cast<int>(firstPageBitmap));
        lcd->SetOrigin(firstPageBitmapControl, 0, 0);
        lcd->AddNewPage();
        lcd->ModifyControlsOnPage(1);
        characterNameText = lcd->AddText(1, 2, 0, 0xa0);
        lcd->SetOrigin(characterNameText, 0, 0);
        healthText = lcd->AddText(1, 0, 0, 0x3e);
        lcd->SetOrigin(healthText, 0x12, 0x16);
        manaOrStaminaText = lcd->AddText(1, 0, 0, 0x3e);
        lcd->SetOrigin(manaOrStaminaText, 0x62, 0x16);
        leftStatBitmap = LoadBitmapW(hInstance, (LPCWSTR)0x67);
        rightStatBitmap = LoadBitmapW(hInstance, (LPCWSTR)0x6f);
        leftStatBitmapControl = lcd->AddBitmap();
        lcd->SetOrigin(leftStatBitmapControl, 0, 0x12);
        rightStatBitmapControl = lcd->AddBitmap();
        lcd->SetOrigin(rightStatBitmapControl, 0x50, 0x12);
        Refresh();
    }
    else
    {
        if (lcd != 0)
            delete lcd;
        lcd = 0;
    }
}

// From src/App/0x006C9A50_CKeyboardLCD_UpdateCharacterInfo.cpp
// FUNCTION: 0x006C9A50
void CKeyboardLCD::UpdateCharacterInfo(void *party, float dt, unsigned char force)
{
    CCCreature *c;
    unsigned id;
    float local_20c;
    float fStack_208;
    wchar_t buf[256];
    int index;

    if (lcd == 0)
        return;
    local_20c = dt + characterUpdateElapsedSeconds;
    characterUpdateElapsedSeconds = local_20c;
    if (!(local_20c > 0.10000000149011612) && force == 0)
        return;
    characterUpdateElapsedSeconds = 0.0f;
    if (party == 0)
        return;
    if (g_clientExoApp == 0)
        id = 0xffffffff;
    else
        id = g_clientExoApp->GetControlledCreatureId();
    ECBase::ECDynArray<unsigned int> *vec = &((CCParty *)party)->activePartyIds;
    if (lcd->ButtonIsPressed(0))
        index = 0;
    else if (lcd->ButtonIsPressed(1))
        index = 1;
    else if (lcd->ButtonIsPressed(2))
        index = 2;
    else if (lcd->ButtonIsPressed(3))
        index = 3;
    else
        goto LAB_skip;
    {
        int cnt = vec->size();
        if (index < cnt)
        {
            id = *(unsigned *)vec->At(index);
        }
    }
LAB_skip:
    c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        FormatText(buf, L"%ls", NameText(((NameAttr<LocString> *)&c->nameAttribute)->Get()));
        lcd->SetText(characterNameText, (int)NameText(((NameAttr<LocString> *)&c->nameAttribute)->Get()));
        FormatText(buf, L"%d/%d", c->GetHealth(), c->GetMaxHealth());
        lcd->SetText(healthText, (int)buf);
        fStack_208 = PropTotal(c->GetStats()->properties, 8);
        local_20c = PropCurrent(c->GetStats()->properties, 8);
        FormatText(buf, L"%d/%d", (int)local_20c, (int)fStack_208);
        lcd->SetText(manaOrStaminaText, (int)buf);
        lcd->SetVisible(rightStatBitmapControl, 1);
        lcd->SetVisible(leftStatBitmapControl, 1);
    }
    lcd->Update();
}

// From src/App/0x006C9D00_CKeyboardLCD_ShowLoading.cpp
// FUNCTION: 0x006C9D00
void CKeyboardLCD::ShowLoading()
{
    if (lcd != 0)
    {
        lcd->FUN_008978D0(1);
        LocString name(0x52153);
        void *t = name.GetText();
        int iVar3;
        if (*(unsigned int *)((char *)t + 0x18) >= 8)
        {
            iVar3 = *(int *)((char *)t + 4);
        }
        else
        {
            iVar3 = (int)t + 4;
        }
        wchar_t buf[256];
        FormatText(buf, L"%ls...", iVar3);
        lcd->SetText(characterNameText, (int)buf);
        lcd->SetText(healthText, (int)&DAT_00adef14);
        lcd->SetText(manaOrStaminaText, (int)&DAT_00adef14);
        lcd->SetBitmap(rightStatBitmapControl, reinterpret_cast<int>(rightStatBitmap));
        lcd->SetBitmap(leftStatBitmapControl, reinterpret_cast<int>(leftStatBitmap));
        lcd->SetVisible(rightStatBitmapControl, 0);
        lcd->SetVisible(leftStatBitmapControl, 0);
        lcd->Update();
    }
}
