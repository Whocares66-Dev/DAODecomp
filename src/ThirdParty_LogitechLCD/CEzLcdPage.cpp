// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CEzLcd.h"
#include "CLCDBitmap.h"
#include "CLCDStreamingText.h"
#include "CLCDText.h"
#pragma hdrstop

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
