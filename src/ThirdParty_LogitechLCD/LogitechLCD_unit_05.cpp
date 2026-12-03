// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CEzLcd.h"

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

#include "CEzLcd.h"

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

#include <vector>

// From src/ThirdParty_LogitechLCD/0x00899030_FUN_00899030.cpp
// FUNCTION: 0x00899030 std::vector<unsigned int>::_Insert_n
template class std::vector<unsigned int>;

#include <list>

class CLCDBase;

// Allocates a list sentinel and points both links back to it.
// From src/ThirdParty_LogitechLCD/0x00899850_FUN_00899850.cpp
// FUNCTION: 0x00899850 std::list<CLCDBase*>::_Buynode
template class std::list<CLCDBase *>;

#include <list>

class CLCDBase;
typedef std::list<CLCDBase *> LCD_OBJECT_LIST;

// Allocates a list node and constructs its links and its LCD object pointer.
// From src/ThirdParty_LogitechLCD/0x008998E0_FUN_008998E0.cpp
// FUNCTION: 0x008998E0 std::list<CLCDBase*>::_Buynode
template LCD_OBJECT_LIST::_Nodeptr LCD_OBJECT_LIST::_Buynode(_Nodeptr, _Nodeptr, CLCDBase *const &);

// Destructor of CLCDStreamingText: removes its texts, releases the font, then
// the strings and base.
#include "CLCDStreamingText.h"
#include <windows.h>

// From src/ThirdParty_LogitechLCD/0x0089A440_FUN_0089A440.cpp
// FUNCTION: 0x0089A440
CLCDStreamingText::~CLCDStreamingText()
{
    RemoveAllText();
    if (m_hFont)
    {
        DeleteObject(m_hFont);
        m_hFont = 0;
    }
}

#include "CLCDStreamingText.h"
#include "CLCDCollection.h"
#include <string>
// Own members +0x40..+0x5F are not touched here (the strings sit at +0x60 and
// +0x7C, the font and alignment at +0x98/+0x9C). Initializes the streaming text and its
// spacing.
// From src/ThirdParty_LogitechLCD/0x0089A530_FUN_0089A530.cpp
// FUNCTION: 0x0089A530
CLCDStreamingText::CLCDStreamingText()
{
    text.erase(text.begin(), text.end());
    gapText.erase(gapText.begin(), gapText.end());
    gapText.assign(L"   ", 3);
    m_hFont = 0;
    textAlignment = 0;
}

// From src/ThirdParty_LogitechLCD/0x0089A000_FUN_0089A000.cpp
// FUNCTION: 0x0089A000
void CLCDStreamingText::OnUpdate(DWORD tickCount)
{
    elapsedUpdateMs = tickCount - lastUpdateTick;
}

// Appends an object to the collection.
// FUNCTION: 0x00899DD0
BOOL CLCDCollection::AddObject(CLCDBase *pObject)
{
    m_Objects.push_back(pObject);
    return TRUE;
}

// Returns the object when the page owns it, otherwise null.
// FUNCTION: 0x00898360
CLCDBase *CEzLcdPage::GetObjectW(HANDLE hObject)
{
    std::list<CLCDBase *>::iterator it = m_Objects.begin();
    while (it != m_Objects.end())
    {
        CLCDBase *pObject = *it;
        if (pObject == hObject)
            return pObject;
        ++it;
    }
    return 0;
}

// FUNCTION: 0x00898520
int CEzLcdPage::SetVisible(int id, int visible)
{
    CLCDBase *pObject = GetObjectW((HANDLE)id);
    if (pObject)
    {
        pObject->Show(visible);
        return S_OK;
    }
    return E_FAIL;
}

// FUNCTION: 0x00899ED0
void CLCDStreamingText::SetFontPointSize(int nPointSize)
{
    LOGFONTW lf;
    ZeroMemory(&lf, sizeof(LOGFONTW));
    GetObjectW(m_hFont, sizeof(LOGFONTW), &lf);
    DeleteObject(m_hFont);
    m_hFont = 0;
    lf.lfHeight = -MulDiv(nPointSize, 96, 72);
    m_hFont = CreateFontIndirectW(&lf);
}

// FUNCTION: 0x00899F60
void CLCDStreamingText::SetFontWeight(int nWeight)
{
    LOGFONTW lf;
    ZeroMemory(&lf, sizeof(LOGFONTW));
    GetObjectW(m_hFont, sizeof(LOGFONTW), &lf);
    DeleteObject(m_hFont);
    m_hFont = 0;
    lf.lfWeight = nWeight;
    m_hFont = CreateFontIndirectW(&lf);
}

// FUNCTION: 0x0089A700
void CLCDStreamingText::SetText(const wchar_t *szText)
{
    if (szText)
    {
        if (wcscmp(text.c_str(), szText) != 0)
        {
            text = szText;
            needsTextBoxRecalc = 1;
            ResetUpdate();
        }
    }
}
