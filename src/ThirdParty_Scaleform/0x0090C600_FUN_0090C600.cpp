#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct Data { int unk0, unk4; LONG refs; };
struct RCPtr { Data* data; void Assign(const RCPtr&); };
struct Object : RCPtr {
 unsigned FUN_0090EEA0();
 int FUN_0090EEE0(int);
 Object* FUN_0090FB90(Object*, unsigned, unsigned);

};
// Removes the trailing path component after the last slash.
// FUNCTION: 0x0090C600
int FUN_0090C600(Object* str) {
 int i = str->FUN_0090EEA0() - 1;
 while (i >= 0) {
  int c = str->FUN_0090EEE0(i);
  if (c == '/' || c == '\\') goto found;
  --i;
 }
 return i >= 0;
 found: {
  Object temp;
  str->Assign(*str->FUN_0090FB90(&temp, 0, i + 1));
  Data* d = temp.data;
  if (InterlockedExchangeAdd(&d->refs,-1)-1==0) GMemory::Free(d);
 }
 return i >= 0;
}

