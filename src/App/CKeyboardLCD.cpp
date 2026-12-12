#include "CKeyboardLCD.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CEzLcd.h"
#include "CreatureProperties.h"
#include "CreatureProperty.h"
#include "Eclipse/PlatformWin32.h"
#include "EclipseGame.h"
#include <stdio.h>
#include <wchar.h>

static inline float PropTotal(CreatureProperties &p, unsigned int id)
{
    if (id < 1000 && id < p.size() && p[id])
    {
        return (*p.At(id))->GetTotal();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < p.heroicProperties.size() && *p.heroicProperties.At(id - 1000))
    {
        return (*p.heroicProperties.At(id - 1000))->GetTotal();
    }
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.size() &&
             CreatureProperties::s_partyProperties[id - 2000])
    {
        return (*CreatureProperties::s_partyProperties.At(id - 2000))->GetTotal();
    }
    return 0.0f;
}
static inline float PropCurrent(CreatureProperties &p, unsigned int id)
{
    if (id < 1000 && id < p.size() && p[id])
    {
        return (*p.At(id))->GetCurrent();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < p.heroicProperties.size() && *p.heroicProperties.At(id - 1000))
    {
        return (*p.heroicProperties.At(id - 1000))->GetCurrent();
    }
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.size() &&
             CreatureProperties::s_partyProperties[id - 2000])
    {
        return (*CreatureProperties::s_partyProperties.At(id - 2000))->GetCurrent();
    }
    return 0.0f;
}

static inline const wchar_t *NameText(const LocString &name)
{
    // GetText resolves the cached text on first use.
    return const_cast<LocString &>(name).GetText()->c_str();
}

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
        lcd->ShowPage(0);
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
    vswprintf_s(buffer, 0x100, format, args);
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
    LocString title(0x295d5);
    int result = lcd->Initialize(title.GetText()->c_str(), 0, 0, 0, 0xa0, 0x2b);
    if (result == 0)
        lcd->SelectDeviceFamily(1);
    if (result == 0 && lcd->IsConnected())
    {
        lcd->SetAsLCDForegroundApp(1);
        HINSTANCE hInstance = static_cast<Eclipse::PlatformWin32 *>(EclipseGame::Get()->platform)->instanceHandle;
        lcd->ModifyControlsOnPage(0);
        firstPageBitmap = LoadBitmapW(hInstance, MAKEINTRESOURCEW(0x70));
        firstPageBitmapControl = lcd->AddBitmap();
        lcd->SetBitmap(firstPageBitmapControl, firstPageBitmap);
        lcd->SetOrigin(firstPageBitmapControl, 0, 0);
        lcd->AddNewPage();
        lcd->ModifyControlsOnPage(1);
        characterNameText = lcd->AddText(1, 2, 0, 0xa0);
        lcd->SetOrigin(characterNameText, 0, 0);
        healthText = lcd->AddText(1, 0, 0, 0x3e);
        lcd->SetOrigin(healthText, 0x12, 0x16);
        manaOrStaminaText = lcd->AddText(1, 0, 0, 0x3e);
        lcd->SetOrigin(manaOrStaminaText, 0x62, 0x16);
        leftStatBitmap = LoadBitmapW(hInstance, MAKEINTRESOURCEW(0x67));
        rightStatBitmap = LoadBitmapW(hInstance, MAKEINTRESOURCEW(0x6f));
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
void CKeyboardLCD::UpdateCharacterInfo(CCParty *party, float dt, unsigned char force)
{
    unsigned id;
    wchar_t buf[256];
    int index;

    if (lcd == 0)
        return;
    float elapsed = dt + characterUpdateElapsedSeconds;
    characterUpdateElapsedSeconds = elapsed;
    if (!(elapsed > 0.1f) && force == 0)
        return;
    characterUpdateElapsedSeconds = 0.0f;
    if (party == 0)
        return;
    if (g_clientExoApp == 0)
        id = 0xffffffff;
    else
        id = g_clientExoApp->GetControlledCreatureId();
    ECBase::ECDynArray<unsigned int> &partyIds = party->activePartyIds;
    if (lcd->ButtonIsPressed(0))
        index = 0;
    else if (lcd->ButtonIsPressed(1))
        index = 1;
    else if (lcd->ButtonIsPressed(2))
        index = 2;
    else if (lcd->ButtonIsPressed(3))
        index = 3;
    else
        goto updateCharacter;
    {
        int cnt = partyIds.size();
        if (index < cnt)
        {
            id = *partyIds.At(index);
        }
    }
updateCharacter:
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        FormatText(buf, L"%ls", NameText(c->nameAttribute.Get()));
        lcd->SetText(characterNameText, NameText(c->nameAttribute.Get()));
        FormatText(buf, L"%d/%d", c->GetHealth(), c->GetMaxHealth());
        lcd->SetText(healthText, buf);
        float total = PropTotal(c->GetStats()->properties, 8);
        float current = PropCurrent(c->GetStats()->properties, 8);
        FormatText(buf, L"%d/%d", static_cast<int>(current), static_cast<int>(total));
        lcd->SetText(manaOrStaminaText, buf);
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
        lcd->ShowPage(1);
        LocString name(0x52153);
        wchar_t buf[256];
        FormatText(buf, L"%ls...", name.GetText()->c_str());
        lcd->SetText(characterNameText, buf);
        lcd->SetText(healthText, L"");
        lcd->SetText(manaOrStaminaText, L"");
        lcd->SetBitmap(rightStatBitmapControl, rightStatBitmap);
        lcd->SetBitmap(leftStatBitmapControl, leftStatBitmap);
        lcd->SetVisible(rightStatBitmapControl, 0);
        lcd->SetVisible(leftStatBitmapControl, 0);
        lcd->Update();
    }
}
