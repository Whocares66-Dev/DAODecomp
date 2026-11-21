#include <stdlib.h>
struct Item { unsigned identifier; int unk4; char pad8[0x48]; unsigned unk50; int unk54; int unk58; };
struct Request { char pad0[0x1c]; int unk1c; int unk20; unsigned unk24; int unk28; };
struct Clock; struct ClockVtable { void* f0; void* f4; unsigned (__thiscall *time)(Clock*); }; struct Clock { ClockVtable* vtable; };
struct Handler { virtual void f0(); virtual int get(); };
struct Service { virtual void f0(); virtual void add(Request*, unsigned); virtual void f8(); virtual void fc(); virtual void f10(); virtual int make(int, Request*); virtual int start(Request*, int, int); };
struct FeslLogger; struct LoggerVtable { void* pad[9]; int (__thiscall *send)(FeslLogger*, Request*, int); }; struct FeslLogger { LoggerVtable* vtable; };
extern Clock PTR_PTR_00bf1dd4;
extern FeslLogger* PTR_DAT_00bf1dec;
extern int DAT_00c1d9e4;
extern unsigned DAT_00c1da1c;
extern void* DAT_00c1da18;
extern "C" void* DAT_00ae16d4[];
void __cdecl FUN_00ad5350();
struct Manager { char pad0[0x1c]; unsigned unk1c; int unk20; int unk24; Service* unk28; char pad2c[0x3394]; Handler* unk33c0; Item* FUN_0042FC80(); int FUN_0042FB90(Request*, const char*); int FUN_00430720(Request*); };
// Starts a request and records its transaction and deadline.
// FUNCTION: 0x00430720
int Manager::FUN_00430720(Request* req) {
 if (req->unk20) return -103;
 int kind = req->unk28;
 if (kind != unk33c0->get()) return -105;
 Item* item = FUN_0042FC80();
 unsigned deadline = PTR_PTR_00bf1dd4.vtable->time(&PTR_PTR_00bf1dd4) + 10000;
 item->unk50 = deadline;
 if (!unk1c || deadline < unk1c) unk1c = deadline;
 item->unk4 = 1;
 unk28->add(req, item->identifier);
 req->unk24 = item->identifier;
 req->unk1c = unk28->start(req, 1, 0);
 volatile int result = 0;
 if (!(DAT_00c1da1c & 1)) { DAT_00c1da1c |= 1; DAT_00c1da18 = DAT_00ae16d4; atexit(FUN_00ad5350); }
 FeslLogger* log = PTR_DAT_00bf1dec;
 int (__thiscall **send)(FeslLogger*, Request*, int) = &log->vtable->send;
 int value = unk28->make(DAT_00c1d9e4, req);
 item->unk58 = (*send)(log, req, value);
 if (!item->unk58) return FUN_0042FB90(req, "->O");
 ++unk20;
 return result;
}


