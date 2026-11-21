#include <string.h>
struct GFxActionLogger {
 virtual void Log();
 int unk4; char unk8, unk9, unkA, unkB; const char* unkC;
 GFxActionLogger(void* a, void* b);
};
typedef struct { void** vtable; char pad4[0xe0]; char unkE4, unkE5, unkE6, unkE7, unkE8; int FUN_00933EA0(); } UnkObject;
typedef struct { char* data; int FUN_0090EEA0(); } UnkString;
// Initializes action logging flags and selects the displayed filename.
// FUNCTION: 0x00933F40
GFxActionLogger::GFxActionLogger(void* a, void* b) {
 UnkObject* p = ((UnkObject* (__thiscall *)(void*))(*(void***)a)[16])(a);
 UnkString* s = (UnkString*)b;
 unk8 = p->unkE4;
 unk9 = p->unkE8 == 0;
 unkC = s->data + 12;
 void* q = ((void* (__thiscall *)(UnkObject*))p->vtable[1])(p);
 const char* name = ((const char* (__thiscall *)(void*))(*(void***)q)[11])(q);
 if (strcmp(s->data + 12, name) == 0) unkA = p->unkE5; else unkA = p->unkE6;
 unk4 = p->FUN_00933EA0();
 if (unkA && !p->unkE7) {
  int i = s->FUN_0090EEA0();
  while (i > 0) {
   if (unkC[i] == '/' || unkC[i] == '\\') { unkC += i + 1; break; }
   --i;
  }
 }
}

