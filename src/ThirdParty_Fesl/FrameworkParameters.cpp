#include "Fesl/FrameworkParameters.h"
#include "Fesl/Debug.h"

extern Fesl::Debug *DAT_00C1D9E8;

// FUNCTION: 0x0041EAE0
void Fesl::FrameworkParameters::SetPS3SysutilCallback(bool enabled, int slot) {
  ps3AutoRegisterSysutilCallback = enabled;
  ps3SysutilCallbackSlot = slot;
}

// FUNCTION: 0x0041EB00
void Fesl::FrameworkParameters::SetLookupOptions(
    const FeslUnknown_0041CD10 &other) {
  lookup.unk04 = other.unk04;
  lookup.unk08 = other.unk08;
}

// FUNCTION: 0x0041EB20
void Fesl::FrameworkParameters::Dump() const {
  Debug *log = DAT_00C1D9E8;
  log->Write("  FrameworkParameters:\n");
  log->Printf(0, "\tOptions: %d  (0x%x):\n", options, options);
  log->Printf(0, "\t\tOPTION_DIRTYSOCK_NO_AUTO_INIT: %s\n",
              options & 1 ? "YES" : "NO");
  log->Printf(0, "\t\tOPTION_DIRTYSOCK_NO_AUTO_IDLE: %s\n",
              options & 2 ? "YES" : "NO");
  log->Printf(0, "\t\tOPTION_XB360_NETWORK_BYPASS_SECURITY: %s\n",
              options & 4 ? "YES" : "NO");
  log->Printf(0, "\t\tOPTION_XB360_NETWORK_USE_SYSTEM_LINK: %s\n",
              options & 8 ? "YES" : "NO");
  log->Printf(0, "\t\tOPTION_DIRTYSOCK_NO_CAPTURE_DEBUG_OUTPUT: %s\n",
              options & 16 ? "YES" : "NO");
  log->Printf(0, "\t PS3AutoRegisterSystuilCB: %s\n",
              ps3AutoRegisterSysutilCallback ? "YES" : "NO");
  if (ps3AutoRegisterSysutilCallback)
    log->Printf(0, "\t   PS3SysutilCallbackSlot: %d\n", ps3SysutilCallbackSlot);
  else
    log->Printf(0, "\t   PS3SysutilCallbackSlot: %d (IGNORED)\n",
                ps3SysutilCallbackSlot);
  log->Printf(0, "\tPacketFragmentationSize: %d bytes\n",
              packetFragmentationSize);
  log->Printf(0, "\tMaxTelemetryEvents: %d events\n", maxTelemetryEvents);
  log->Printf(0, "\tMaxDefaultSimultaneousTxnCount: %d\n",
              maxDefaultSimultaneousTxnCount);
  log->Printf(0, "\tMaxActiveNpIdLookups: ", maxActiveNpIdLookups);
  log->Printf(0, "\tNpIdLookupThreadPrio: ", npIdLookupThreadPriority);
}

// FUNCTION: 0x00423EA0
bool Fesl::FrameworkParameters::vf10() const {
  return ps3AutoRegisterSysutilCallback;
}

// FUNCTION: 0x00423EB0
void Fesl::FrameworkParameters::SetNpIdLookupLimits(int maxLookups,
                                                    int threadPriority) {
  maxActiveNpIdLookups = maxLookups;
  npIdLookupThreadPriority = threadPriority;
}
