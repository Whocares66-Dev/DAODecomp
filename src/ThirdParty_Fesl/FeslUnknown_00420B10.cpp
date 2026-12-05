// FLAGS: /O2 /Ob2 /Oy /GS /EHsc /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00420B10.h"
#include <string.h>

extern int DAT_00C1DA0C;

namespace Fesl
{

// Clears the cached state.
// FUNCTION: 0x0041E270 Fesl::UserInfo::`scalar deleting destructor'
// FUNCTION: 0x00420B10
void UserInfoImpl::SetSessionId(int first, int second)
{
    if (!(sessionIdLow | sessionIdHigh))
    {
        sessionIdLow = first;
        sessionIdHigh = second;
    }
}

// FUNCTION: 0x00420B40
unsigned char UserInfoImpl::GetSessionId(unsigned int *out)
{
    if (out != 0 && hasExternalId != 0)
    {
        memcpy(out, &externalId, sizeof(externalId));
    }
    return hasExternalId;
}

// FUNCTION: 0x00420B70
unsigned char UserInfoImpl::FUN_00420B70(unsigned *out)
{
    if (out != 0 && active != 0)
        memcpy(out, data, 36);
    return active;
}

// FUNCTION: 0x00420BA0
int UserInfoImpl::FUN_00420BA0(int index) const
{
    return 0 < flags[index];
}

// FUNCTION: 0x00425500
UserInfoImpl::UserInfoImpl()
{
    name[0] = 0;
    userId = 0;
    sessionIdLow = 0;
    sessionIdHigh = 0;
    hasExternalId = 0;
    active = 0;
    memset(flags, 0, sizeof(flags));
    sequenceId = DAT_00C1DA0C;
    DAT_00C1DA0C = DAT_00C1DA0C + 1;
}

// FUNCTION: 0x00425560
unsigned __int64 UserInfoImpl::GetUnk88() const
{
    return userId;
}

// FUNCTION: 0x00425570
unsigned __int64 UserInfoImpl::GetUnkB0() const
{
    return externalId;
}

// FUNCTION: 0x00425580
UserInfoImpl::~UserInfoImpl()
{
    name[0] = 0;
    userId = 0;
    sessionIdLow = 0;
    sessionIdHigh = 0;
    hasExternalId = 0;
    active = 0;
    memset(flags, 0, sizeof(flags));
}

// FUNCTION: 0x004255D0
void UserInfoImpl::SetNameAndId(const char *source, int first, int second)
{
    if (!name[0])
    {
        if (!source)
            name[0] = 0;
        else
            strncpy(name, source, 0x80);
    }
    if (!userId)
    {
        unsigned *pair = reinterpret_cast<unsigned *>(&userId);
        pair[0] = first;
        pair[1] = second;
    }
}

// FUNCTION: 0x0042A090 Fesl::UserInfoImpl::`scalar deleting destructor'

const char *UserInfoImpl::GetUnk04() const
{
    return name;
}

unsigned UserInfoImpl::GetUnkAC() const
{
    return static_cast<unsigned>(sequenceId);
}

} // namespace Fesl

int DAT_00C1DA0C;
