// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDStreamingText.h"
#include "CLCDGfx.h"
#include "CLCDText.h"
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#pragma hdrstop

// From src/ThirdParty_LogitechLCD/0x00899E10_CLCDStreamingText_Show.cpp
// FUNCTION: 0x00899E10
void CLCDStreamingText::Show(BOOL bShow)
{
    CLCDCollection::Show(bShow);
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

// From src/ThirdParty_LogitechLCD/0x0089A000_FUN_0089A000.cpp
// FUNCTION: 0x0089A000
void CLCDStreamingText::OnUpdate(DWORD tickCount)
{
    elapsedUpdateMs = tickCount - lastUpdateTick;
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

void CLCDStreamingText::SetScrollSpeed(int speed)
{
    scrollPixelsPerSecond = speed;
}

void CLCDStreamingText::SetScrollStep(int step)
{
    scrollStepPixels = step;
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

HRESULT CLCDStreamingText::Initialize()
{
    isScrolling = 0;
    scrollDelayMs = 2000;
    scrollPixelsPerSecond = 7;
    scrollStepPixels = 7;
    lastUpdateTick = 0;
    elapsedUpdateMs = 0;
    lastUpdateTick = GetTickCount();
    needsTextBoxRecalc = FALSE;
    firstTextBox = NULL;
    scrollRemainderPixels = 0.0f;

    m_hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    if (m_hFont != NULL)
        SetFontPointSize(8);

    return CLCDCollection::Initialize();
}

void CLCDStreamingText::SetOrigin(POINT pt)
{
    m_Origin = pt;
    SetOrigin(pt.x, pt.y);
}

void CLCDStreamingText::SetOrigin(int nX, int nY)
{
    m_Origin.x = nX;
    m_Origin.y = nY;

    std::list<CLCDBase *>::iterator it = m_Objects.begin();
    if (it != m_Objects.end())
    {
        CLCDBase *pObject = *it;
        POINT ptOldOrigin = pObject->GetOrigin();
        pObject->SetOrigin(nX, nY);

        if (ptOldOrigin.x != nX && ptOldOrigin.y != nY)
            ResetUpdate();
    }
}

void CLCDStreamingText::SetGapText(const wchar_t *szGapText)
{
    if (szGapText && wcscmp(gapText.c_str(), szGapText) != 0)
    {
        gapText.assign(szGapText, wcslen(szGapText));
        needsTextBoxRecalc = TRUE;
    }
}

void CLCDStreamingText::ResetUpdate()
{
    isScrolling = 0;
    elapsedUpdateMs = 0;
    lastUpdateTick = GetTickCount();
    firstTextBox = NULL;
    scrollRemainderPixels = 0.0f;

    needsTextBoxRecalc = TRUE;
    RemoveAllText();
    AddText(text.c_str());
}

void CLCDStreamingText::RecalcTextBoxOrigins()
{
    if (m_Objects.size() <= 1)
        return;

    int nOrgOffset = 0;
    std::list<CLCDBase *>::iterator it = m_Objects.begin();
    while (it != m_Objects.end())
    {
        CLCDText *pText = static_cast<CLCDText *>(*it);
        pText->SetLogicalSize(pText->GetHExtent().cx, pText->GetHExtent().cy);

        POINT &ptOrigin = pText->GetLogicalOrigin();
        if (nOrgOffset == 0)
            nOrgOffset = pText->GetLogicalOrigin().x;

        pText->SetLogicalOrigin(nOrgOffset, ptOrigin.y);
        nOrgOffset += pText->GetHExtent().cx;

        ++it;
    }
}

BOOL CLCDStreamingText::RecalcTextBoxes(CLCDGfx &rGfx)
{
    std::list<CLCDBase *>::iterator it = m_Objects.begin();
    if (it == m_Objects.end())
        return FALSE;

    CLCDText *pText = static_cast<CLCDText *>(*it);

    LOGFONTW lf;
    GetObjectW(m_hFont, sizeof(LOGFONTW), &lf);
    pText->SetFont(lf);

    CLCDCollection::OnDraw(rGfx);

    if (it != m_Objects.end())
    {
        if (pText->GetHExtent().cx > GetWidth())
        {
            pText->SetAlignment(DT_LEFT);
            AddText(gapText.c_str());
            AddText(text.c_str());
            AddText(gapText.c_str());
        }
        else
        {
            pText->SetAlignment(textAlignment);
        }
    }

    CLCDCollection::OnDraw(rGfx);
    RecalcTextBoxOrigins();

    return TRUE;
}

void CLCDStreamingText::ApplyOrigins(int nOffset)
{
    std::list<CLCDBase *>::iterator it = m_Objects.begin();
    while (it != m_Objects.end())
    {
        CLCDText *pText = static_cast<CLCDText *>(*it);
        POINT &ptOrigin = pText->GetLogicalOrigin();
        pText->SetLogicalOrigin(ptOrigin.x + nOffset, ptOrigin.y);
        ++it;
    }

    if (abs(firstTextBox->GetLogicalOrigin().x) >= firstTextBox->GetHExtent().cx)
    {
        m_Objects.pop_front();
        m_Objects.push_back(firstTextBox);
        RecalcTextBoxOrigins();
        firstTextBox = static_cast<CLCDText *>(*m_Objects.begin());
    }
}

void CLCDStreamingText::OnDraw(CLCDGfx &rGfx)
{
    if (needsTextBoxRecalc)
    {
        RecalcTextBoxes(rGfx);
        needsTextBoxRecalc = FALSE;
        return;
    }

    switch (isScrolling)
    {
    case 0:
        if (elapsedUpdateMs > (DWORD)scrollDelayMs)
        {
            isScrolling = 1;
            elapsedUpdateMs = 0;
            lastUpdateTick = GetTickCount();
        }
        break;
    case 1: {
        float fDistance = (float)((DWORD)scrollPixelsPerSecond * elapsedUpdateMs) / 1000.0f;
        lastUpdateTick = GetTickCount();

        if (m_Objects.size() > 1)
        {
            float fTotDistance = fDistance + scrollRemainderPixels;
            scrollRemainderPixels = (fTotDistance >= (float)(DWORD)scrollStepPixels)
                                        ? (float)(fTotDistance - (int)fTotDistance)
                                        : fTotDistance;

            if (fTotDistance < 0.0f)
                fTotDistance = 0.0f;
            if (scrollRemainderPixels < 0.0f)
                scrollRemainderPixels = 0.0f;

            if (fTotDistance >= (float)(DWORD)scrollStepPixels)
                ApplyOrigins(-1 * (int)fTotDistance);
        }
        break;
    }
    default:
        break;
    }

    CLCDCollection::OnDraw(rGfx);
}
