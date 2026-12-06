// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CEzLcd.h"
#include "CLCDBitmap.h"
#include "CLCDStreamingText.h"
#include "CLCDText.h"
#include <new>
#pragma hdrstop

extern "C" void _ReadWriteBarrier();

// Creates and configures a text object and adds it to the collection.
// FUNCTION: 0x00897E10
CLCDBase *CLCDCollection::AddText(int kind, int size, unsigned align, int width, int lines)
{
    CLCDBase *text = 0;
    int height = 13, point = 8, origin = -1;
    switch (kind)
    {
    case 0: {
        CLCDStreamingText *p = new CLCDStreamingText;
        p->Initialize();
        p->SetOrigin(0, 0);
        p->SetFontFaceName(L"Microsoft Sans Serif");
        p->SetTextAlignment(align);
        p->SetText(L" ");
        p->SetGapText(L"       ");
        p->SetScrollSpeed(7);
        p->SetScrollStep(7);
        p->SetScrollDelay(2000);
        if (size == 0)
        {
            height = 12;
            point = 7;
            origin = -3;
        }
        else if (size == 1)
        {
            height = 13;
            point = 8;
            origin = -1;
        }
        else if (size == 2)
        {
            p->SetFontWeight(700);
            height = 20;
            point = 12;
            origin = -2;
        }
        p->SetSize(width, height);
        p->SetFontPointSize(point);
        p->SetLogicalOrigin(0, origin);
        p->SetObjectType(LG_SCROLLING_TEXT);

        text = p;
        break;
    }
    case 1: {
        CLCDText *q = new CLCDText;
        q->Initialize();
        q->SetOrigin(0, 0);
        q->SetFontFaceName(L"Microsoft Sans Serif");
        q->SetAlignment(align);
        q->SetBackgroundMode(2);
        q->SetText(L" ");
        if (size == 0)
        {
            height = lines * 12;
            point = 7;
            origin = -3;
        }
        else if (size == 1)
        {
            height = lines * 13;
            point = 8;
            origin = -1;
        }
        else if (size == 2)
        {
            q->SetFontWeight(700);
            height = lines * 20;
            point = 12;
            origin = -2;
        }
        q->SetSize(width, height);
        q->SetFontPointSize(point);
        q->SetLogicalOrigin(0, origin);
        q->SetObjectType(LG_STATIC_TEXT);
        if (lines > 1)
            q->SetWordWrap(true);

        text = q;
        break;
    }
    default:
        return 0;
    }
    AddObject(text);
    return text;
}

// Creates a CLCDBitmap of the given size at origin 0,0 and adds it to the
// collection.
// From src/ThirdParty_LogitechLCD/0x008980A0_FUN_008980A0.cpp
// FUNCTION: 0x008980A0
CLCDBitmap *CLCDCollection::AddBitmap(int w, int h)
{
    CLCDBitmap *bmp = new CLCDBitmap;
    bmp->Initialize();
    bmp->SetOrigin(0, 0);
    bmp->SetSize(w, h);
    AddObject(bmp);
    return bmp;
}

// Initializes an LCD page and clears its current and previous button states.
// From src/ThirdParty_LogitechLCD/0x00898220_FUN_00898220.cpp
// FUNCTION: 0x00898220
CEzLcdPage::CEzLcdPage(CEzLcd *parent, int width, int height)
{
    unk70 = parent;
    unk74 = width;
    unk78 = height;
    for (int i = 0; i < 4; ++i)
    {
        buttonState[i] = 0;
        previousButtonState[i] = 0;
    }
}

// Deletes each display object owned by the page.
// From src/ThirdParty_LogitechLCD/0x008982C0_FUN_008982C0.cpp
// FUNCTION: 0x008982C0
CEzLcdPage::~CEzLcdPage()
{
    _ReadWriteBarrier();
    std::list<CLCDBase *>::iterator current = m_Objects.begin();
    while (current != m_Objects.end())
    {
        CLCDBase *object = *current;
        delete object;
        ++current;
    }
}

// FUNCTION: 0x00898360
CLCDBase *CEzLcdPage::GetObjectW(int handle)
{
    for (std::list<CLCDBase *>::iterator it = m_Objects.begin(); it != m_Objects.end(); ++it)
    {
        CLCDBase *object = *it;
        if ((int)object == handle)
            return object;
    }
    return 0;
}

// Sets the text of a page object when its type supports text.
// FUNCTION: 0x008983D0
int CEzLcdPage::FUN_008983D0(int id, const wchar_t *text, int reset)
{
    CLCDBase *obj = GetObjectW(id);
    if (obj && (obj->GetObjectType() == LG_STATIC_TEXT || obj->GetObjectType() == LG_SCROLLING_TEXT))
    {
        if (obj->GetObjectType() == LG_STATIC_TEXT)
        {
            static_cast<CLCDText *>(obj)->SetText(text);
            return 0;
        }
        if (obj->GetObjectType() == LG_SCROLLING_TEXT)
        {
            static_cast<CLCDStreamingText *>(obj)->SetText(text);
            if (reset)
                obj->ResetUpdate();
            return 0;
        }
    }
    return 0x80004005;
}

// FUNCTION: 0x00898460
int CEzLcdPage::SetBitmap(int id, HBITMAP bitmap)
{
    if (bitmap != 0)
    {
        CLCDBase *object = GetObjectW(id);
        if (object != 0)
        {
            static_cast<CLCDBitmap *>(object)->SetBitmap(bitmap);
            return 0;
        }
    }
    return 0x80004005;
}

// Checks an LCD object's position and sets it.
// FUNCTION: 0x00898490
int CEzLcdPage::SetOrigin(int id, int x, int y)
{
    CLCDBase *object = GetObjectW(id);
    SIZE size = object->GetSize();
    LGObjectType type = object->GetObjectType();
    if ((type == 0 || type == 1 || type == 3) && (x < 0 || y < 0 || size.cx + x > 160))
        MessageBoxW(0, L"ERROR: text or progress bar object is out of bounds", L"Logitech LCD", 0x30);
    object->SetOrigin(x, y);
    return 0;
}

// FUNCTION: 0x00898520
int CEzLcdPage::SetVisible(int handle, int visible)
{
    CLCDBase *object = GetObjectW(handle);
    if (object)
    {
        object->Show(visible);
        return 0;
    }
    return 0x80004005;
}

// From src/ThirdParty_LogitechLCD/0x00898550_FUN_00898550.cpp
// FUNCTION: 0x00898550
int CEzLcdPage::SetText(int handle, int text)
{
    return FUN_008983D0(handle, reinterpret_cast<const wchar_t *>(text), 0);
}

void CEzLcdPage::OnLCDButtonDown(int button)
{
    switch (button)
    {
    case 1:
        buttonState[0] = 1;
        break;
    case 2:
        buttonState[1] = 1;
        break;
    case 4:
        buttonState[2] = 1;
        break;
    case 8:
        buttonState[3] = 1;
        break;
    default:
        break;
    }
    unk70->vfunction1(button);
}

void CEzLcdPage::OnLCDButtonUp(int button)
{
    switch (button)
    {
    case 1:
        buttonState[0] = 0;
        break;
    case 2:
        buttonState[1] = 0;
        break;
    case 4:
        buttonState[2] = 0;
        break;
    case 8:
        buttonState[3] = 0;
        break;
    default:
        break;
    }
    unk70->vfunction2(button);
}
