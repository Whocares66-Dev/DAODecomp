typedef struct { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void Print(const char*); virtual void Log(int, const char*, ...); } Logger;
extern Logger* DAT_00C1D9E8;
typedef struct { int unk0; unsigned unk4; int unk8, unkC, unk10, unk14; char pad18[4]; bool unk1C; char pad1D[15]; int unk2C, unk30; } FrameworkParameters;
// Prints the framework parameters to the global logger.
// FUNCTION: 0x0041EB20
void __fastcall FUN_0041EB20(FrameworkParameters* p) {
 Logger* log = DAT_00C1D9E8;
 log->Print("  FrameworkParameters:\n");
 log->Log(0, "\tOptions: %d  (0x%x):\n", p->unk4, p->unk4);
 log->Log(0, "\t\tOPTION_DIRTYSOCK_NO_AUTO_INIT: %s\n", p->unk4 & 1 ? "YES" : "NO");
 log->Log(0, "\t\tOPTION_DIRTYSOCK_NO_AUTO_IDLE: %s\n", p->unk4 & 2 ? "YES" : "NO");
 log->Log(0, "\t\tOPTION_XB360_NETWORK_BYPASS_SECURITY: %s\n", p->unk4 & 4 ? "YES" : "NO");
 log->Log(0, "\t\tOPTION_XB360_NETWORK_USE_SYSTEM_LINK: %s\n", p->unk4 & 8 ? "YES" : "NO");
 log->Log(0, "\t\tOPTION_DIRTYSOCK_NO_CAPTURE_DEBUG_OUTPUT: %s\n", p->unk4 & 16 ? "YES" : "NO");
 log->Log(0, "\t PS3AutoRegisterSystuilCB: %s\n", p->unk1C ? "YES" : "NO");
 if (p->unk1C) log->Log(0, "\t   PS3SysutilCallbackSlot: %d\n", p->unk8); else log->Log(0, "\t   PS3SysutilCallbackSlot: %d (IGNORED)\n", p->unk8);
 log->Log(0, "\tPacketFragmentationSize: %d bytes\n", p->unkC);
 log->Log(0, "\tMaxTelemetryEvents: %d events\n", p->unk10);
 log->Log(0, "\tMaxDefaultSimultaneousTxnCount: %d\n", p->unk14);
 log->Log(0, "\tMaxActiveNpIdLookups: ", p->unk2C);
 log->Log(0, "\tNpIdLookupThreadPrio: ", p->unk30);
}


