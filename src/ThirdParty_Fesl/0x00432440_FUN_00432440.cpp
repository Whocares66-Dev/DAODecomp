#include <string.h>
typedef struct {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6();
} Callback;
typedef struct { char pad0[0x8ac]; char unk8AC[0x80]; } Data;
typedef struct { char pad0[0x24]; Callback* unk24; char pad28[0x54]; Data* unk7C; } Context;
typedef struct { void FUN_00432440(const char*); int unk0; Context* unk4; } Object;
// Sets a string on the connected context and notifies its callback.
// FUNCTION: 0x00432440
void Object::FUN_00432440(const char* value) {
 if (unk4) {
  char* dst = unk4->unk7C->unk8AC;
  if (!value) { *dst = 0; } else {
  strncpy(dst, value, 0x80); }
  unk4->unk24->f6();
 }
}


