// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/UserInfoListReader.h"
#include "Fesl/UserInfoRecord.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>

namespace Fesl
{
// FUNCTION: 0x00421D00
UserInfoListReader *UserInfoListReader::Init(TxnPacket *fields)
{
    count = 0;
    owner = fields;
    const char *value = fields->Find("userInfo.[]");
    count = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
    return this;
}

// FUNCTION: 0x00425C60
bool UserInfoListReader::ReadAt(unsigned index, UserInfoRecord *out)
{
    char key[64];
    if (!out || index >= count)
        return false;
    sprintf(key, "userInfo.%i.userName", index);
    TxnPacket *fields = owner;
    const char *value = fields->Find(key);
    if (value)
        DirtySDK::TagFieldGetString(value, out->name, 64, "");
    else
        out->name[0] = 0;
    sprintf(key, "userInfo.%i.userId", index);
    out->userId = owner->GetNumber64(key, 0);
    sprintf(key, "userInfo.%i.masterUserId", index);
    fields = owner;
    out->masterUserId = fields->GetNumber64(key, 0);
    sprintf(key, "userInfo.%i.xuid", index);
    out->xuid = owner->GetNumber64(key, 0);
    sprintf(key, "userInfo.%i.namespace", index);
    fields = owner;
    char *nameSpace = out->nameSpace;
    value = fields->Find(key);
    if (value)
        DirtySDK::TagFieldGetString(value, nameSpace, 16, "");
    else
        nameSpace[0] = 0;
    return true;
}
} // namespace Fesl
