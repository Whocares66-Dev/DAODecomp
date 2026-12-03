// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/ServerInfoImpl.h"
#include "Fesl/DebugImpl.h"
#include <string.h>

extern Fesl::Debug *DAT_00C1D9E8;

extern const char DAT_00AE1CE8[];

namespace Fesl
{
// FUNCTION: 0x0041E880
void ServerInfoImpl::SetFeslHostOverride(const char *text, int value)
{
    feslPort = value;
    char *dst = feslHostOverride;
    if (text == 0)
    {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x40);
}

// FUNCTION: 0x0041E8B0
void ServerInfoImpl::SetMessengerHostOverride(const char *text, int value)
{
    messengerPortOverride = value;
    char *dst = messengerHostOverride;
    if (text == 0)
    {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x40);
}

// FUNCTION: 0x0041E8E0
void ServerInfoImpl::SetTheaterHostOverride(const char *text, int value)
{
    theaterPortOverride = value;
    char *dst = theaterHostOverride;
    if (text == 0)
    {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x40);
}

// FUNCTION: 0x0041E910
void ServerInfoImpl::SetEnvironment(int value)
{
    environment = value;
    if (value < 0)
    {
        environment = 1;
        goto resetId;
    }
    if (value <= 2)
    {
        serviceId360 = 0x45410004;
        if (value != 1)
            DAT_00C1D9E8->Write(DAT_00AE1CE8);
        return;
    }
    environment = 1;
resetId:
    serviceId360 = 0;
}

// FUNCTION: 0x0041E960
void ServerInfoImpl::SetSSLDisabled(bool value)
{
    sslDisabled = value;
}

// FUNCTION: 0x0041E970
bool ServerInfoImpl::IsSSLDisabled() const
{
    return sslDisabled;
}

// FUNCTION: 0x0041E980
void ServerInfoImpl::Dump() const
{
    Debug *log = DAT_00C1D9E8;
    log->Write("  ServerInfo:\n");
    log->Printf(0, "\tclientString: \"%s\"\n", clientString);
    log->Printf(0, "\tfeslPort: %d\n", feslPort);
    const char *env;
    switch (environment)
    {
    case 0:
        env = "stest";
        break;
    case 1:
        env = "";
        break;
    case 2:
        env = "scert";
        break;
    default:
        env = "";
    }
    log->Printf(0, "\tenvironment: \"%s\"\n", env);
    log->Printf(0, "\t360FeslServiceId: %d (0x%x)\n", serviceId360, serviceId360);
    log->Printf(0, "\tFeslHostOverride: \"%s\"\n", feslHostOverride);
    log->Printf(0, "\tMessengerHostOverride: \"%s\"\n", messengerHostOverride);
    if (messengerPortOverride)
        log->Printf(0, "\tMessengerPortOverride: %d\n", messengerPortOverride);
    else
        log->Write("\tMessengerPortOverride: NONE\n");
    log->Printf(0, "\tTheaterHostOverride: \"%s\"\n", theaterHostOverride);
    if (theaterPortOverride)
        log->Printf(0, "\tTheaterPortOverride: %d\n", theaterPortOverride);
    else
        log->Write("\tTheaterPortOverride: NONE\n");
    log->Printf(0, "\tSSL: %s\n", sslDisabled ? "Disabled" : "Enabled");
}

// The same body as TitleInfoImpl::SetSKU, folded with it at 0x00423D60.
void ServerInfoImpl::SetClientString(const char *value)
{
    char *dst = clientString;
    if (value == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, value, 0x20);
}

// FUNCTION: 0x00423E40
int ServerInfoImpl::GetEnvironment() const
{
    return environment;
}

// FUNCTION: 0x00423E50
void ServerInfoImpl::SetUnk30(const char *s)
{
    char *dst = unk30;
    if (s == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x20);
}

} // namespace Fesl

const char DAT_00AE1CE8[] =
    "\n\n********  NOTE:  FESL environment override specified to a non-production environment.\n   For retail builds "
    "please remove any references to SetFeslEnvironmentOverride in your code. ********* \n\n";
