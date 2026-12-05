// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CEzLcd.h"
#include <vector>
#include <list>
#include "CLCDStreamingText.h"
#include <windows.h>
#include "CLCDCollection.h"
#include <string>
#pragma hdrstop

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

// From src/ThirdParty_LogitechLCD/0x00899030_FUN_00899030.cpp
// FUNCTION: 0x00898B90 std::allocator<CLCDManager *>::allocate
template CLCDManager **std::allocator<CLCDManager *>::allocate(size_type);

// FUNCTION: 0x00899030 std::vector<CLCDManager *>::_Insert_n
template void std::vector<CLCDManager *>::_Insert_n(iterator, size_type, CLCDManager *const &);

class CLCDBase;

// Allocates a list sentinel and points both links back to it.
// From src/ThirdParty_LogitechLCD/0x00899850_FUN_00899850.cpp
// FUNCTION: 0x00899850 std::list<CLCDBase *>::_Buynode
template std::list<CLCDBase *>::_Nodeptr std::list<CLCDBase *>::_Buynode();

class CLCDBase;
typedef std::list<CLCDBase *> LCD_OBJECT_LIST;

// Allocates a list node and constructs its links and its LCD object pointer.
// From src/ThirdParty_LogitechLCD/0x008998E0_FUN_008998E0.cpp
// FUNCTION: 0x008998E0 std::list<CLCDBase*>::_Buynode
template LCD_OBJECT_LIST::_Nodeptr LCD_OBJECT_LIST::_Buynode(_Nodeptr, _Nodeptr, CLCDBase *const &);

// Destructor of CLCDStreamingText: removes its texts, releases the font, then
// the strings and base.

// From src/ThirdParty_LogitechLCD/0x0089A000_FUN_0089A000.cpp
// FUNCTION: 0x0089A000
void CLCDStreamingText::OnUpdate(DWORD tickCount)
{
    elapsedUpdateMs = tickCount - lastUpdateTick;
}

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
