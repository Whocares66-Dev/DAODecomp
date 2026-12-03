// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDCollection.h"
#include "CLCDBase.h"
#include "CLCDStreamingText.h"
#include "CLCDText.h"
#include <windows.h>
#include <list>

// From src/ThirdParty_LogitechLCD/0x00899990_FUN_00899990.cpp
// FUNCTION: 0x00899990
CLCDCollection::~CLCDCollection()
{
}

// From src/ThirdParty_LogitechLCD/0x00899CA0_FUN_00899CA0.cpp
// FUNCTION: 0x00899CA0 CLCDCollection::CLCDCollection
CLCDCollection::CLCDCollection()
{
}

// FUNCTION: 0x00899DD0
BOOL CLCDCollection::AddObject(CLCDBase *object)
{
    m_Objects.push_back(object);
    return TRUE;
}

// Creates and configures a text object and adds it to the collection.
// FUNCTION: 0x00897E10
CLCDBase *CLCDCollection::FUN_00897E10(int kind, int size, unsigned align, int width, int lines)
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
