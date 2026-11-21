#include <windows.h>
#include <process.h>
#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)
class GThread;

class GWaitable { public: virtual ~GWaitable(); int unk4; struct { void (__fastcall *first)(GThread*); void (__fastcall *second)(GThread*, int); } *unk8; int unkC, unk10; bool Wait(unsigned int); };

class GThread : public GWaitable, public GAcquireInterface {
public:
 enum ThreadState { State0, State1, State2 };
 virtual bool Start(ThreadState);
 ThreadState GetThreadState() const;
 volatile LONG unk18, unk1C;
 unsigned int unk20;
 uintptr_t unk24;
 int unk28;
};
void __fastcall FUN_00418630(char*);
void FUN_00418C10(void*);
void FUN_00418C90(void*);
unsigned int __stdcall FUN_00418D50(void*);
// FUNCTION: 0x00418DC0
bool GThread::Start(ThreadState state) {
 if (!state) return false;
 if (GetThreadState() && !Wait(-1)) return false;
 FUN_00418630((char*)this);
 unk8->first(this);
 FUN_00418C10(this);
 unk28 = 0;
 InterlockedExchange(&unk1C, 0);
 InterlockedExchange(&unk18, state != State1 ? 8 : 0);
 unk24 = _beginthreadex(0, unk20, FUN_00418D50, this, 0, 0);
 if (!unk24) {
  InterlockedExchange(&unk18, 0);
  unk8->second(this, 0);
  FUN_00418C90(this);
  return false;
 }
 return true;
}

