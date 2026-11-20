#include <stdlib.h>
struct State;
void __fastcall FUN_00433EC0(State*);
struct State { void** vtable; };
extern struct { void** vtable; State* state; } *DAT_00C1DA20;
extern void* DAT_00BF1DEC;
extern unsigned DAT_00C1DA1C;
extern void* DAT_00C1DA18;
extern void* PTR_FUN_00AE16D4;
void __cdecl FUN_00AD5350();
// Shuts down the active Fesl object and its state.
// FUNCTION: 0x00434FD0
void FUN_00434FD0() {
 if (DAT_00C1DA20) {
  State* state = DAT_00C1DA20->state;
  if (state) FUN_00433EC0(state);
  ((void (__thiscall *)(void*))DAT_00C1DA20->vtable[0x94/4])(DAT_00C1DA20);
  if (DAT_00C1DA20) ((void (__thiscall *)(void*, int))DAT_00C1DA20->vtable[0x80/4])(DAT_00C1DA20, 1);
  DAT_00C1DA20 = 0;
  if (state) ((void (__thiscall *)(State*, int))state->vtable[0])(state, 1);
  if (!(DAT_00C1DA1C & 1)) {
   DAT_00C1DA1C |= 1;
   DAT_00C1DA18 = &PTR_FUN_00AE16D4;
   atexit(FUN_00AD5350);
  }
  ((void (__thiscall *)(void*))(*(void***)DAT_00BF1DEC)[8])(DAT_00BF1DEC);
 }
}

