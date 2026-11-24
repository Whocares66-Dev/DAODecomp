// 0x0079B0B0 CCTrigger::CCTrigger.
#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CCTrigger.h"

// the exe calls these out of line
namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
}
extern unsigned char DAT_00B593FE;


#pragma inline_depth(0)
// FUNCTION: 0x0079B0B0
CCTrigger::CCTrigger() : CCObject(DAT_00B593FE, -1), linkedToFlags(0), autoRemoveKey(0), trapOneShot(1), cursor(0),
    highlightHeight(0.1f), pointCount(0), points(0), outlineCount(0), outlineIndices(0), pad49C(0), creatorId(-1),
    unk4A4(-1), unk4A8(-1), unk4AC(0), unk4B0(0), minX(0.0f), maxX(0.0f), minY(0.0f), maxY(0.0f), unk4D0(0)
{
    unk4E0 = 0.0f;
    unk4E4 = 0.0f;
    unk4E8 = 0.0f;
    unk4F0 = 0.0f;
    unk4F4 = 0.0f;
    unk4F8 = 0.0f;
    *(volatile int*)&spawnHandled = 0;
    g_clientExoApp->aiMaster->SetAILevel(this, 0);
}
