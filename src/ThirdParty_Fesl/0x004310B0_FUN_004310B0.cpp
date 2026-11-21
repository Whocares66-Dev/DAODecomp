#include <stdlib.h>
struct FeslObject;
struct FeslResult;
struct FeslResultVtable { void* pad; int (__thiscall *get)(FeslResult*); };
struct FeslResult { FeslResultVtable* vtable; };
struct FeslObjectVtable { void* pad[4]; FeslResult* (__thiscall *get)(FeslObject*); };
struct FeslObject { FeslObjectVtable* vtable; };
struct FeslCallbacks { void* table; void (*a)(); void (*b)(); };
extern int DAT_00AE2DD4;
extern FeslCallbacks* DAT_00C1D9E0;
extern int DAT_00C1D9E4, DAT_00C1D9E8;
extern char DAT_00C1D9FC, DAT_00C1D9FD;
extern FeslObject* DAT_00C1DA08;
void FUN_0041CDD0(); void FUN_0041CDE0();
namespace Fesl { struct Debug { static void Init(); }; }
void FUN_00427E20(); void* FUN_00430B10(); int FUN_00435AA0(int, int);
// Initializes Fesl services and checks the supplied object's configuration.
// FUNCTION: 0x004310B0
int FUN_004310B0(FeslObject* p) {
 int status; if (!p || p != DAT_00C1DA08) status = -114; else {
 if (!DAT_00C1D9E0) {
   FeslCallbacks* c = (FeslCallbacks*)malloc(12);
   if (c) { c->table = &DAT_00AE2DD4; c->a = FUN_0041CDD0; c->b = FUN_0041CDE0; DAT_00C1D9E0 = c; }
   else DAT_00C1D9E0 = 0;
   DAT_00C1D9FC = 1;
 }
 if (!DAT_00C1D9E8) { Fesl::Debug::Init(); DAT_00C1D9FD = 1; }
 FUN_00430B10();
 FeslResult* result = p->vtable->get(p);
 int x = DAT_00C1D9E4;
 status = FUN_00435AA0(x, result->vtable->get(result)); if (status) { FUN_00427E20(); status = -115; } }
 return status;
}



