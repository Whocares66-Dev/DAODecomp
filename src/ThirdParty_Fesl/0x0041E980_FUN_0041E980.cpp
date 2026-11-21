struct Logger {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void Print(const char*);
 virtual void Format(int, const char*, ...);
};
extern Logger* DAT_00C1D9E8;
struct ServerInfo {
 int unk0, unk4, unk8, unkC;
 char unk10[64], unk50[64], unk90[64], unkD0[64];
 bool unk110; char pad111[3]; int unk114, unk118;
 void FUN_0041E980();
};
// Prints the server configuration.
// FUNCTION: 0x0041E980
void ServerInfo::FUN_0041E980() {
 Logger* log = DAT_00C1D9E8;
 log->Print("  ServerInfo:\n");
 log->Format(0, "\tclientString: \"%s\"\n", unk10);
 log->Format(0, "\tfeslPort: %d\n", unk4);
 const char* env;
 switch (unk114) { case 0: env = "stest"; break; case 1: env = ""; break; case 2: env = "scert"; break; default: env = ""; }
 log->Format(0, "\tenvironment: \"%s\"\n", env);
 log->Format(0, "\t360FeslServiceId: %d (0x%x)\n", unk118, unk118);
 log->Format(0, "\tFeslHostOverride: \"%s\"\n", unk50);
 log->Format(0, "\tMessengerHostOverride: \"%s\"\n", unk90);
 if (unk8) log->Format(0, "\tMessengerPortOverride: %d\n", unk8);
 else log->Print("\tMessengerPortOverride: NONE\n");
 log->Format(0, "\tTheaterHostOverride: \"%s\"\n", unkD0);
 if (unkC) log->Format(0, "\tTheaterPortOverride: %d\n", unkC);
 else log->Print("\tTheaterPortOverride: NONE\n");
 log->Format(0, "\tSSL: %s\n", unk110 ? "Disabled" : "Enabled");
}

