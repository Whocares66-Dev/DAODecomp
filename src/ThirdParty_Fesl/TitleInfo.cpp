#include "Fesl/TitleInfo.h"
#include <string.h>

namespace Fesl
{

// FUNCTION: 0x00423D40
void TitleInfo::SetClientVersion(const char* text)
{
    char* dst = clientVersion;
    if (!text) {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x10);
}

// FUNCTION: 0x00423D60
void TitleInfo::SetSKU(const char* s)
{
    char* dst = sku;
    if (s == 0) {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x20);
}

// FUNCTION: 0x00423D80
void TitleInfo::SetPS3TitleId(const char* value)
{
    char* destination = ps3TitleId;
    if (value == 0) {
        *destination = 0;
        return;
    }
    strncpy(destination, value, 0x10);
}

// FUNCTION: 0x00423DB0
void TitleInfo::SetPS3CommunicationId(const char* s)
{
    char* dst = ps3CommunicationId;
    if (s == 0) {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x0a);
}

// FUNCTION: 0x00423DD0
void TitleInfo::SetPS3SPID(const char* s)
{
    char* dst = ps3Spid;
    if (s == 0) {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 8);
}

// FUNCTION: 0x00423E00
void TitleInfo::SetUnk38(const char* s)
{
    char* dst = unk38;
    if (s == 0) {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x20);
}

// FUNCTION: 0x00423E20
void TitleInfo::SetXb360MultiSessionsCheck(bool value)
{
    xb360MultiSessionsCheck = value;
}

// FUNCTION: 0x00423E30
bool TitleInfo::GetXb360MultiSessionsCheck() const
{
    return xb360MultiSessionsCheck;
}

} // namespace Fesl
