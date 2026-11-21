struct Logger { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Print(const char*); virtual void Log(int,const char*,...); };
extern Logger* DAT_00C1D9E8;
extern const char DAT_00AE4158[];
struct ServerInfo { void FUN_0041E980(); };
struct Flags { unsigned a:3; unsigned b:1; };
__forceinline bool hasFlag(Flags* f) { return f->b ? true : false; }
struct TitleInfo; struct FrameworkParameters; struct Registrar; struct Params;
struct ClubManagerParameters { void Dump(); };
void __fastcall FUN_004240E0(TitleInfo*);
void __fastcall FUN_0041EB20(FrameworkParameters*);
void __fastcall FUN_0041F640(Registrar*);
void __fastcall FUN_0041ECD0(Params*);
void __fastcall FUN_0041F250(void*);
// Prints the configuration sections to the global logger.
// FUNCTION: 0x004299C0
void __fastcall FUN_004299C0(char* self, void*, const char* name) {
 Logger* log = DAT_00C1D9E8;
 log->Log(0, DAT_00AE4158, name);
 log->Print("---------------------------------------\n");
 ((ServerInfo*)(self+0x88))->FUN_0041E980();
 log->Print("\n");
 FUN_004240E0((TitleInfo*)(self+4));
 log->Print("\n");
 FUN_0041EB20((FrameworkParameters*)(self+0x1a4));
 log->Print("\n");
 FUN_0041F640((Registrar*)(self+0x1d8));
 log->Print("\n");
 FUN_0041ECD0((Params*)(self+0x1ec));
 log->Print("\n");
 Logger* other = DAT_00C1D9E8;
 other->Print("  AssociationManagerParameters:\n");
 other->Log(0, "\tRECENT_PLAYERS_LIST:\n\t\tPresence: %s\n", hasFlag((Flags*)(self+0x1fc)) ? "YES" : "NO");
 log->Print("\n");
 ((ClubManagerParameters*)(self+0x204))->Dump();
 log->Print("\n");
 FUN_0041F250(self+0x21c);
 log->Print("---------------------------------------\n");
}


