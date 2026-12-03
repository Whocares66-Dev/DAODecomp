// The original translation unit of the object 0x004740B0..0x00474290 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "MessageRegistryRows.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/PostedMessage.h"
#include "PartyBackpackChangedMessage.h"
#include "MessageRegistry.h"

extern MessageRegistry *g_messageRegistry;

#include "HttpManager.h"
#include <string>
#include "Online/EntitlementInfo.h"
#include "StringTable.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x004740B0_MessageRegistry_Get.cpp
// FUNCTION: 0x004740B0
MessageRegistry *MessageRegistry::Get()
{
    if (g_messageRegistry == 0)
    {
        g_messageRegistry = new MessageRegistry();
    }
    return g_messageRegistry;
}

// From src/Messaging/0x004D7F40_MessageRegistry_GetRow.cpp

// FUNCTION: 0x00474130
Online::HttpRecord::HttpRecord() : isPost(false), type(0)
{
}

// From src/Online/0x00474190_Online_EntitlementInfo_EntitlementInfo.cpp
// FUNCTION: 0x00474190
Online::EntitlementInfo::EntitlementInfo()
{
}

// From src/Online/0x004741E0_Online_EntitlementInfo_EntitlementInfo.cpp
// FUNCTION: 0x004741E0 Online::EntitlementInfo::~EntitlementInfo
#pragma inline_depth(0)
void dao_emit_EntitlementInfo_dtor(Online::EntitlementInfo *p)
{
    p->~EntitlementInfo();
}
#pragma inline_depth()

// From src/Resources/0x00474240_StringTable_GetStringAtOffset.cpp
// FUNCTION: 0x00474240
void *__cdecl StringTable::GetStringAtOffset(void *out, void *blob, int offset)
{
    volatile int z = 0;
    const wchar_t *s;
    if (offset != -1)
        s = (const wchar_t *)((int)((StringTable *)blob)->data + 4 + offset);
    else
        s = L"";
    ((ECBase::ECString *)out)->ECBase::ECString::ECString(s);
    return out;
}
