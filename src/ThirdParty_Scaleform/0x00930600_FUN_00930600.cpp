#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <stdlib.h>
struct GASEnvironment;
struct RefObj { char* text; int unk4; int unk8; int refs; int unk10; unsigned length; __forceinline char* GetText() const { _ReadWriteBarrier(); return text; } void FUN_009802B0(); __forceinline void Release() { --refs; _ReadWriteBarrier(); if (refs == 0) FUN_009802B0(); } };
#pragma pack(push, 4)
struct Value { unsigned char type; char pad[3]; union { double number; int integer; }; void FUN_00983360(); };
#pragma pack(pop)
struct GASValue { int* FUN_00983980(RefObj**, GASEnvironment*, int) const; };
struct ScaleformValue { int FUN_00983C00(GASEnvironment*); };
struct State { int unk0; Value* result; char pad8[16]; GASEnvironment* env; int count; char* FUN_00983430(unsigned); };

struct GASNumberCtorFunction { static double NaN(); };
// Parses the first argument as an integer with an optional radix.
// FUNCTION: 0x00930600
void FUN_00930600(State* state) {
 if (state->count < 1) return;
 RefObj* str;
 int radix = 10;
 ((GASValue*)state->FUN_00983430(0))->FUN_00983980(&str, state->env, -1);
 unsigned len = str->length;
 int skip = 0;
 if (state->count >= 2) {
  radix = ((ScaleformValue*)state->FUN_00983430(1))->FUN_00983C00(state->env);
  if (radix < 2 || radix > 36) {
   double value = GASNumberCtorFunction::NaN();
   Value* out = state->result;
   if (out->type >= 5) out->FUN_00983360();
   out->type = 3; out->number = value;
   str->Release();
   return;
  }
 } else if (len > 1 && str->text[0] == '0') {
  skip = 1; radix = 8;
  if (str->text[1] == 'x' || str->text[1] == 'X') { radix = 16; skip = 2; }
 }
 char* start = str->text;
 char* end = 0;
 long value = strtol(str->GetText() + skip, &end, radix);
 start += skip;
 if (start == end && radix != 8) {
  double nan = GASNumberCtorFunction::NaN();
  Value* out = state->result;
  if (out->type >= 5) out->FUN_00983360();
  out->type = 3; out->number = nan;
 } else {
  Value* out = state->result;
  if (out->type >= 5) out->FUN_00983360();
  out->type = 4; out->integer = value;
 }
 str->Release();
}

