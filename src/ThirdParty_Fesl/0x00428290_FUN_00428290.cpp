typedef void (__cdecl *Callback3)(struct Entry*,int,int);
typedef void (__cdecl *Callback2)(int,int);
#include <string.h>
struct FUN_0041E300 { void Remove(int); };
struct EntryData { void* unk0; int unk4; int (__cdecl *unk8)(EntryData*); void (__cdecl *unkC)(EntryData*); char unk10[1]; };
struct Entry { void (__cdecl *unk0)(Entry*,int,int); int unk4; void (__cdecl *unk8)(int,int); int unkC, unk10, unk14, unk18; EntryData* unk1C; };
struct Logger { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void __cdecl log(int,const char*,...); };
extern Logger* DAT_00C1D9E8;
// These two interface vptrs and their offsets are established by 0x00428380.
struct FeslBaseA { virtual ~FeslBaseA() throw(); };
struct FeslBaseB { virtual ~FeslBaseB() throw(); virtual void FUN_00428290(int); };
struct FeslDerived : FeslBaseA, FeslBaseB {
 Entry entries[4]; int count; FUN_0041E300* manager;
 virtual void FUN_00428290(int);
};
// Processes completed entries and clears their callbacks.
// FUNCTION: 0x00428290
void FeslDerived::FUN_00428290(int unused) {
 EntryData** cursor = &entries[0].unk1C;
 int i=4; do {
  Entry* p = (Entry*)(cursor - 7);
  if (((*((Callback3*)(cursor -7))) || (*((Callback2*)(cursor -5)))) && (*cursor) && (*cursor)->unk8((*cursor))) {
   --count;
   if (count < 1) manager->Remove((int)static_cast<FeslBaseB*>(this));
   int address=(*cursor)->unk4; int port=(*((int*)(cursor -1)));
   if ((*((Callback3*)(cursor -7)))) (*((Callback3*)(cursor -7)))(p,port,address);
   else if ((*((Callback2*)(cursor -5)))) (*((Callback2*)(cursor -5)))(port,address);
   Logger* logger=DAT_00C1D9E8;
   logger->log(0x100,"name: %s,port: %d,address: %d\n",(*cursor)->unk10,(*((int*)(cursor -1))),(*cursor)->unk4);
   (*cursor)->unkC((*cursor));
   (*((Callback3*)(cursor -7)))=0; (*((int*)(cursor -6)))=0; memset(&(*((Callback2*)(cursor -5))),0,16); (*((int*)(cursor -1)))=0; (*cursor)=0;
  }
 cursor += 8; } while (--i);
}

