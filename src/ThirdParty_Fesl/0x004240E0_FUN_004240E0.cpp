struct Logger {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void print(const char*);
 virtual void format(int, const char*, ...);
};
extern Logger* DAT_00c1d9e8;
struct TitleInfo { int unk0, unk4, unk8, unkc; char unk10[0x20]; char unk30[0x28]; char unk58[0x10]; char unk68[0x10]; char unk78[10]; bool unk82; };
// Prints the title information through the global logger.
// FUNCTION: 0x004240E0
void __fastcall FUN_004240E0(TitleInfo* p) {
 Logger* log = DAT_00c1d9e8;
 log->print("  TitleInfo:\n");
 log->format(0, "\tclientVersion: \"%s\"\n", p->unk68);
 log->format(0, "\tSKU: \"%s\"\n", p->unk10);
 const char* platform;
 switch (p->unk8) { case 0: platform = "PC"; break; case 1: platform = "XBOX360"; break; case 2: platform = "PS3"; break; default: platform = "PC"; }
 log->format(0, "\tplatformOverride: \"%s\"  (Actual Platform: \"%s\")\n", platform, "PC");
 log->format(0, "\t360TitleId: %d (0x%x)\n", p->unk4, p->unk4);
 log->format(0, "\tPS3TitleId: \"%s\"\n", p->unk58);
 log->format(0, "\tPS3CommunicationId: \"%s\"\n", p->unk78);
 log->format(0, "\tPS3SPID: \"%s\"\n", p->unk30);
 log->format(0, "\tPS3ContentMinimumAge: %d\n", p->unkc);
 log->format(0, "\tXb360MultiSessionsCheck: %s\n", p->unk82 ? "YES" : "NO");
}

