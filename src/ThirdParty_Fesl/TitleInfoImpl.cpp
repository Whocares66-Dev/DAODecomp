// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/DebugImpl.h"
#include "Fesl/TitleInfoImpl.h"
#include <string.h>

extern Fesl::Debug *DAT_00C1D9E8;

namespace Fesl
{
// FUNCTION: 0x00423D40
void TitleInfoImpl::SetClientVersion(const char *text)
{
    char *dst = clientVersion;
    if (!text)
    {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x10);
}

// FUNCTION: 0x00423D60
void TitleInfoImpl::SetSKU(const char *s)
{
    char *dst = sku;
    if (s == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x20);
}

// FUNCTION: 0x00423D80
void TitleInfoImpl::SetPS3TitleId(const char *value)
{
    char *destination = ps3TitleId;
    if (value == 0)
    {
        *destination = 0;
        return;
    }
    strncpy(destination, value, 0x10);
}

} // namespace Fesl

// FUNCTION: 0x00423DA0
const char *Fesl::TitleInfoImpl::GetPS3CommunicationId() const
{
    return ps3CommunicationId;
}

namespace Fesl
{
// FUNCTION: 0x00423DB0
void TitleInfoImpl::SetPS3CommunicationId(const char *s)
{
    char *dst = ps3CommunicationId;
    if (s == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x0a);
}

// FUNCTION: 0x00423DD0
void TitleInfoImpl::SetPS3SPID(const char *s)
{
    char *dst = ps3Spid;
    if (s == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 8);
}

// FUNCTION: 0x00423E00
void TitleInfoImpl::SetUnk38(const char *s)
{
    char *dst = unk38;
    if (s == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x20);
}

// FUNCTION: 0x00423E20
void TitleInfoImpl::SetXb360MultiSessionsCheck(bool value)
{
    xb360MultiSessionsCheck = value;
}

// FUNCTION: 0x00423E30
bool TitleInfoImpl::GetXb360MultiSessionsCheck() const
{
    return xb360MultiSessionsCheck;
}

// FUNCTION: 0x004240E0
void TitleInfoImpl::Dump() const
{
    Debug *log = DAT_00C1D9E8;
    log->Write("  TitleInfo:\n");
    log->Printf(0, "\tclientVersion: \"%s\"\n", clientVersion);
    log->Printf(0, "\tSKU: \"%s\"\n", sku);
    const char *platform;
    switch (platformOverride)
    {
    case 0:
        platform = "PC";
        break;
    case 1:
        platform = "XBOX360";
        break;
    case 2:
        platform = "PS3";
        break;
    default:
        platform = "PC";
        break;
    }
    log->Printf(0, "\tplatformOverride: \"%s\"  (Actual Platform: \"%s\")\n", platform, "PC");
    log->Printf(0, "\t360TitleId: %d (0x%x)\n", xb360TitleId, xb360TitleId);
    log->Printf(0, "\tPS3TitleId: \"%s\"\n", ps3TitleId);
    log->Printf(0, "\tPS3CommunicationId: \"%s\"\n", ps3CommunicationId);
    log->Printf(0, "\tPS3SPID: \"%s\"\n", ps3Spid);
    log->Printf(0, "\tPS3ContentMinimumAge: %d\n", ps3ContentMinimumAge);
    log->Printf(0, "\tXb360MultiSessionsCheck: %s\n", xb360MultiSessionsCheck ? "YES" : "NO");
}
} // namespace Fesl
