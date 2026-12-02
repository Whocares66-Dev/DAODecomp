// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include "Fesl/FeslUnknown_0041D1C0.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00428B40.h"

using Fesl::FeslUnknown_0041F960;

#include "DirtySDK/NetConn.h"

// From src/ThirdParty_Fesl/0x0042DB70_FUN_0042DB70.cpp
// Builds a Fesl request with connection and group information.
// FUNCTION: 0x0042DB70
void Fesl::FeslUnknown_00428B40::FUN_0042DB70(FeslUnknown_0041F960 *obj, unsigned port, unsigned intPort,
                                              void *callback, __int64 *groups, unsigned count, int type,
                                              __int64 groupId)
{
    int bufData[16];
    char *buf = (char *)bufData;
    int keyData[64];
    char *key = (char *)keyData;
    obj->FUN_0041FE20();
    obj->SetMessageType(0x4547414d);
    obj->SetUnk28(3);
    if (callback)
        static_cast<FeslUnknown_0041D1C0 *>(callback)->vf58(obj, "R-U-", "");
    obj->FUN_00424580("PORT", port);
    unsigned addr = DirtySDK::NetConnStatus('addr', 0, 0, 0);
    if (addr)
    {
        sprintf(buf, "%hu.%hu.%hu.%hu", addr >> 24, (unsigned char)(addr >> 16), (unsigned char)(addr >> 8),
                (unsigned char)addr);
        obj->FUN_00424580("R-INT-PORT", intPort);
        obj->FUN_00424690("R-INT-IP", buf);
    }
    if (groups && count > 0)
    {
        obj->FUN_00424580("GROUP.[]", count);
        for (unsigned i = 0; i < count; ++i)
        {
            sprintf(key, "GROUP.%i", i);
            sprintf(buf, "%I64d", groups[i]);
            obj->FUN_00424690(key, buf);
        }
    }
    if (groupId)
    {
        sprintf(buf, "%I64d", groupId);
        obj->FUN_00424690("R-GROUPID", buf);
    }
    if (type == 0)
        obj->FUN_00424690("PTYPE", "P");
    else if (type == 1)
        obj->FUN_00424690("PTYPE", "O");
}
