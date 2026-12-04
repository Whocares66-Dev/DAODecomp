// The original translation unit of the object 0x006FA1D0..0x006FA480 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ObjectTimer.h"
#include "EC/WorldTimer.h"
#include "CClientExoApp.h"
#include "CResLST.h"

extern "C" char *__cdecl strncpy(char *dst, const char *src, unsigned int count);

struct LstTagHolder
{
    ECBase::ECString s;
    LstTagHolder() : s(L"LST ")
    {
    }
};

// From src/Core/0x006FA1D0_ObjectTimer_Update.cpp
// FUNCTION: 0x006FA1D0
void ObjectTimer::Update()
{
    int a = 0;
    unsigned int b = 0;
    int d = 0;
    int c = 0;
    EC::WorldTimer *wt = g_clientExoApp->worldTimer;
    wt->WorldTime(&a, &b);
    if (this->lastMilliseconds == 0 && this->lastDay == 0)
    {
        this->lastMilliseconds = b;
        this->lastDay = a;
        return;
    }
    wt->SubtractTimes(a, b, this->lastDay, this->lastMilliseconds, &d, &c);
    this->deltaMilliseconds = c;
    this->lastDay = a;
    this->lastMilliseconds = b;
}

// From src/Resources/0x006FA260_CResLST_CResLST.cpp
// FUNCTION: 0x006FA260
CResLST::CResLST(ResRef *arg) : CResGFF(0x814, LstTagHolder().s, arg)
{
    strncpy((char *)this + 0x58, "LST ", 4);
}

// folded in the exe with Stub::ZeroDwords_0_4_8 (0x0041CAF0)
ObjectTimer::ObjectTimer() : lastMilliseconds(0), lastDay(0), deltaMilliseconds(0)
{
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
ObjectTimer::~ObjectTimer()
{
}
