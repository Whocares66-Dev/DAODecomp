// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDStreamingText.h"
#include "CLCDCollection.h"
#include <string>
// Own members +0x40..+0x5F are not touched here (the strings sit at +0x60 and
// +0x7C, the ints at +0x98/+0x9C). Initializes the streaming text and its
// spacing.
// FUNCTION: 0x0089A530
CLCDStreamingText::CLCDStreamingText()
{
    m_sGap.erase(m_sGap.begin(), m_sGap.end());
    m_sText.erase(m_sText.begin(), m_sText.end());
    m_sText.assign(L"   ", 3);
    m_hFont = 0;
    unk9C = 0;
}
