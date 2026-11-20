#include <stdlib.h>
#pragma pack(push, 4)
struct RefObj { char* text; int unk4, unk8, unkC; void FUN_009802B0(); __forceinline void Release() { --unkC; if (unkC == 0) FUN_009802B0(); } };
struct Value { unsigned char type; char pad[3]; double number; void FUN_00983360(); void FUN_00983980(RefObj**, void*, int); };
struct State { int unk0; Value* result; int pad[4]; void* block; int count; char* FUN_00983430(unsigned); };
#pragma pack(pop)
char* __fastcall FUN_00983430(State*, void*, unsigned);
struct GASNumberCtorFunction { static double NaN(); };
struct Text {
 RefObj* data;
 void Release() { data->Release(); }
 __forceinline double Parse(char*& end) const {
  const char* start = data->text;
  end = 0;
  double n = strtod(data->text, &end);
  if (start == end) return GASNumberCtorFunction::NaN();
  return n;
 }
};
// Parses the first argument as a number and stores the result.
// FUNCTION: 0x00930760
void FUN_00930760(State* state) {

    if (state->count >= 1) {
        char* end;
        Text text;
        ((Value*)state->FUN_00983430(0))->FUN_00983980(&text.data, state->block, -1);
        double number = text.Parse(end);
        Value* result = state->result;
        if (result->type >= 5) result->FUN_00983360();
        result->type = 3;
        result->number = number;
        text.Release();

    }
}



