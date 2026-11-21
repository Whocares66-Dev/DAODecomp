#include <string.h>
struct Fields { void* input; int unk4; };
bool __fastcall FUN_00421970(Fields*, void*, char*, int*, int);
int FUN_0041E7E0(int, int, int);
struct Stub { unsigned GetDword_0x20(); };
typedef void (*Callback)();
void FUN_00437BA0();
void __fastcall FUN_004380E0(int*, void*, Callback, int, int, void*);
namespace Fesl { class Allocator { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void* Allocate(int, int); virtual void Free(void*, int); static Allocator* GetInstance(); }; }
struct Pair { char* name; int value; };
// Reads fields, reports a result, and frees the copied field names.
// FUNCTION: 0x00433F90
int __fastcall FUN_00433F90(int*** self, void*, Stub* volatile input) {

 int count; int value; Fields fields; fields.unk4 = 0; fields.input = input; count = 0; value = 0;
 struct Buffer { int data[32]; } buffer; char* name = (char*)&buffer; char* names[32]; Pair pairs[32];
 while (((bool (__thiscall *)(Fields*, char*, int*, int))FUN_00421970)(&fields, name, &value, 128)) {
  int length = strlen(name);
  char* copy = (char*)Fesl::Allocator::GetInstance()->Allocate(length + 1, 2);
  names[count] = copy;
  { char* src = name; char* dst = copy; char c; do { c = *src++; *dst++ = c; } while (c); }
  pairs[count].name = copy; pairs[count].value = value;
  if (++count >= 32) break;
 }
 unsigned code = input->GetDword_0x20();
 if (code == 0xa0 || code == 0xa3) FUN_0041E7E0(0x41434354, 0x45525252, code);
 int** context = self[1];
 int* target = context[0x70 / 4] ? context[0x70 / 4] : (int*)&context[0x30 / 4];
 ((void (__thiscall *)(int*, Callback, int, int, void*))FUN_004380E0)(target, FUN_00437BA0, input->GetDword_0x20(), count, pairs);
 for (int i = 0; i < count; ++i) Fesl::Allocator::GetInstance()->Free(names[i], 2);
 return 0x15;
}






