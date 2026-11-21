#include <string.h>
struct FeslBuf { void Reset(); };
struct FeslObject {
 char pad[0x18]; unsigned unk18; char pad1[0xc]; unsigned unk28;
 void FUN_00424580(unsigned, unsigned);
 void FUN_00424690(const char*, const char*);
};
// Builds a FESL report with identifiers, category and an optional reason.
// FUNCTION: 0x004293F0
void __stdcall FUN_004293F0(FeslObject* p, unsigned lid, unsigned gid, unsigned pid, int type, const char* reason) {
 ((FeslBuf*)p)->Reset();
 p->unk18 = 0x41425553;
 p->unk28 = 3;
 p->FUN_00424580((unsigned)"LID", lid);
 p->FUN_00424580((unsigned)"GID", gid);
 if (pid) p->FUN_00424580((unsigned)"PID", pid);
 const char* s;
 switch (type) {
 case 1: s = "Language"; break;
 case 2: s = "Harassment"; break;
 case 3: s = "Cheating"; break;
 case 4: s = "Illegal"; break;
 case 5: s = "General"; break;
 case 6: s = "Other"; break;
 default: s = 0; break;
 }
 if (s) p->FUN_00424690("TYPE", s);
 if (reason && strlen(reason)) p->FUN_00424690("REASON", reason);
}
