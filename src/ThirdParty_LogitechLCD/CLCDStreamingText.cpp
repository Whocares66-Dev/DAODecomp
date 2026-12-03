// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDStreamingText.h"
#include "CLCDText.h"
#include <string.h>
#include <wchar.h>

// FUNCTION: 0x00899ED0
void CLCDStreamingText::SetFontPointSize(int nSize)
{
    LOGFONTW lf;
    memset(&lf, 0, sizeof(lf));
    GetObjectW(m_hFont, sizeof(lf), &lf);
    DeleteObject(m_hFont);
    m_hFont = 0;
    lf.lfHeight = -MulDiv(nSize, 96, 72);
    m_hFont = CreateFontIndirectW(&lf);
}

// FUNCTION: 0x00899F60
void CLCDStreamingText::SetFontWeight(int nWeight)
{
    LOGFONTW lf;
    memset(&lf, 0, sizeof(lf));
    GetObjectW(m_hFont, sizeof(lf), &lf);
    DeleteObject(m_hFont);
    m_hFont = 0;
    lf.lfWeight = nWeight;
    m_hFont = CreateFontIndirectW(&lf);
}

// FUNCTION: 0x0089A700
void CLCDStreamingText::SetText(const wchar_t *text)
{
    if (text && wcscmp(this->text.c_str(), text) != 0)
    {
        this->text.assign(text, wcslen(text));
        needsTextBoxRecalc = 1;
        ResetUpdate();
    }
}

// Recreates the font with a replacement face name.
// FUNCTION: 0x00899E40
void CLCDStreamingText::SetFontFaceName(const wchar_t *name)
{
    if (name)
    {
        LOGFONTW lf;
        memset(&lf, 0, sizeof(lf));
        GetObjectW(m_hFont, sizeof(lf), &lf);
        DeleteObject(m_hFont);
        m_hFont = 0;
        wcsncpy_s(lf.lfFaceName, 32, name, 32);
        m_hFont = CreateFontIndirectW(&lf);
    }
}

// FUNCTION: 0x00899FE0
void CLCDStreamingText::SetTextAlignment(int alignment)
{
    textAlignment = alignment;
}

// FUNCTION: 0x00899FF0
void CLCDStreamingText::SetScrollDelay(int delayMs)
{
    scrollDelayMs = delayMs;
}

void CLCDStreamingText::SetScrollSpeed(int speed)
{
    scrollPixelsPerSecond = speed;
}

void CLCDStreamingText::SetScrollStep(int step)
{
    scrollStepPixels = step;
}

// Appends a text box showing text, laid out like the stream, and returns its index.
// FUNCTION: 0x0089A800
int CLCDStreamingText::AddText(const wchar_t *text)
{
    CLCDText *box = new CLCDText;
    box->Initialize();
    box->SetText(text);
    box->SetOrigin(GetOrigin().x, GetOrigin().y);
    box->SetLogicalOrigin(GetLogicalOrigin().x, GetLogicalOrigin().y);
    box->SetSize(GetWidth(), GetHeight());
    box->SetBackgroundMode(OPAQUE);
    LOGFONTW font;
    GetObjectW(m_hFont, sizeof(font), &font);
    box->SetFont(font);
    needsTextBoxRecalc = TRUE;
    m_Objects.push_back(box);
    if (!firstTextBox)
        firstTextBox = box;
    return (int)m_Objects.size() - 1;
}

// FUNCTION: 0x0089A230
void CLCDStreamingText::RemoveAllText()
{
    std::list<CLCDBase *>::iterator i = m_Objects.begin();
    while (i != m_Objects.end())
    {
        delete *i;
        ++i;
    }
    m_Objects.erase(m_Objects.begin(), m_Objects.end());
}
