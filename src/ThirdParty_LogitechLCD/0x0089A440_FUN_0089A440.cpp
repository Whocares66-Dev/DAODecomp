// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
// Destructor of CLCDStreamingText: removes its texts, releases the font, then
// the strings and base.
#include "CLCDStreamingText.h"
#include <windows.h>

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
