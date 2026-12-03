// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/FrameworkParametersImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/FeslUnknown_00436AA0.h"

// The lookup options' two tag-selector slots: write and read the address (32 bits) and the port (16 bits) through
// the archive, then report its stream's error.
// FUNCTION: 0x0041CD10
int Fesl::FeslUnknown_0041CD10::vf04(void *output)
{
    FeslUnknown_00436AA0 *archive = static_cast<FeslUnknown_00436AA0 *>(output);
    archive->FUN_00436AC0(address);
    archive->FUN_00436AA0(port);
    return archive->stream->error;
}

// FUNCTION: 0x0041CD40
int Fesl::FeslUnknown_0041CD10::vf08(void *input)
{
    FeslUnknown_00436AA0 *archive = static_cast<FeslUnknown_00436AA0 *>(input);
    archive->FUN_00436B80(reinterpret_cast<unsigned *>(&address));
    archive->ReadUInt16(reinterpret_cast<unsigned short *>(&port));
    return archive->stream->error;
}

// FUNCTION: 0x0041EAE0
void Fesl::FrameworkParametersImpl::SetPS3SysutilCallback(bool enabled, int slot)
{
    ps3AutoRegisterSysutilCallback = enabled;
    ps3SysutilCallbackSlot = slot;
}

// FUNCTION: 0x0041EB00
void Fesl::FrameworkParametersImpl::SetLookupOptions(const FeslUnknown_0041CD10 &other)
{
    lookup.address = other.address;
    lookup.port = other.port;
}

// FUNCTION: 0x0041EB20
void Fesl::FrameworkParametersImpl::Dump() const
{
    Debug *log = DAT_00C1D9E8;
    log->Write("  FrameworkParameters:\n");
    log->Printf(0, "\tOptions: %d  (0x%x):\n", options, options);
    log->Printf(0, "\t\tOPTION_DIRTYSOCK_NO_AUTO_INIT: %s\n", options & 1 ? "YES" : "NO");
    log->Printf(0, "\t\tOPTION_DIRTYSOCK_NO_AUTO_IDLE: %s\n", options & 2 ? "YES" : "NO");
    log->Printf(0, "\t\tOPTION_XB360_NETWORK_BYPASS_SECURITY: %s\n", options & 4 ? "YES" : "NO");
    log->Printf(0, "\t\tOPTION_XB360_NETWORK_USE_SYSTEM_LINK: %s\n", options & 8 ? "YES" : "NO");
    log->Printf(0, "\t\tOPTION_DIRTYSOCK_NO_CAPTURE_DEBUG_OUTPUT: %s\n", options & 16 ? "YES" : "NO");
    log->Printf(0, "\t PS3AutoRegisterSystuilCB: %s\n", ps3AutoRegisterSysutilCallback ? "YES" : "NO");
    if (ps3AutoRegisterSysutilCallback)
        log->Printf(0, "\t   PS3SysutilCallbackSlot: %d\n", ps3SysutilCallbackSlot);
    else
        log->Printf(0, "\t   PS3SysutilCallbackSlot: %d (IGNORED)\n", ps3SysutilCallbackSlot);
    log->Printf(0, "\tPacketFragmentationSize: %d bytes\n", packetFragmentationSize);
    log->Printf(0, "\tMaxTelemetryEvents: %d events\n", maxTelemetryEvents);
    log->Printf(0, "\tMaxDefaultSimultaneousTxnCount: %d\n", maxDefaultSimultaneousTxnCount);
    log->Printf(0, "\tMaxActiveNpIdLookups: ", maxActiveNpIdLookups);
    log->Printf(0, "\tNpIdLookupThreadPrio: ", npIdLookupThreadPriority);
}

// FUNCTION: 0x00423EA0
bool Fesl::FrameworkParametersImpl::vf10() const
{
    return ps3AutoRegisterSysutilCallback;
}

// FUNCTION: 0x00423EB0
void Fesl::FrameworkParametersImpl::SetNpIdLookupLimits(int maxLookups, int threadPriority)
{
    maxActiveNpIdLookups = maxLookups;
    npIdLookupThreadPriority = threadPriority;
}

const char *DAT_00BF1084 = "NULL";
