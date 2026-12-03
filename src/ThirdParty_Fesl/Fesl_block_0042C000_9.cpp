// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/TheaterService.h"

using Fesl::TxnPacket;

#include "DirtySDK/NetConn.h"

// From src/ThirdParty_Fesl/0x0042DB70_FUN_0042DB70.cpp
// Builds a Fesl request with connection and group information.
// FUNCTION: 0x0042DB70
void Fesl::TheaterService::FUN_0042DB70(TxnPacket *obj, unsigned port, unsigned intPort,
                                              void *callback, __int64 *groups, unsigned count, int type,
                                              __int64 groupId)
{
    int bufData[16];
    char *buf = (char *)bufData;
    int keyData[64];
    char *key = (char *)keyData;
    obj->Clear();
    obj->SetMessageType(0x4547414d);
    obj->SetUnk28(3);
    if (callback)
        static_cast<TagFieldReader *>(callback)->vf58(obj, "R-U-", "");
    obj->SetNumber("PORT", port);
    unsigned addr = DirtySDK::NetConnStatus('addr', 0, 0, 0);
    if (addr)
    {
        sprintf(buf, "%hu.%hu.%hu.%hu", addr >> 24, (unsigned char)(addr >> 16), (unsigned char)(addr >> 8),
                (unsigned char)addr);
        obj->SetNumber("R-INT-PORT", intPort);
        obj->SetString("R-INT-IP", buf);
    }
    if (groups && count > 0)
    {
        obj->SetNumber("GROUP.[]", count);
        for (unsigned i = 0; i < count; ++i)
        {
            sprintf(key, "GROUP.%i", i);
            sprintf(buf, "%I64d", groups[i]);
            obj->SetString(key, buf);
        }
    }
    if (groupId)
    {
        sprintf(buf, "%I64d", groupId);
        obj->SetString("R-GROUPID", buf);
    }
    if (type == 0)
        obj->SetString("PTYPE", "P");
    else if (type == 1)
        obj->SetString("PTYPE", "O");
}
