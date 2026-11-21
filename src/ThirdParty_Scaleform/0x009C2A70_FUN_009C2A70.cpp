struct Block;
#pragma pack(push, 4)
struct Value { unsigned char type; char pad[3]; double number; void FUN_00983360(); double FUN_00983A20(Block*); };
#pragma pack(pop)
struct State { int pad; Value* result; int pad2[4]; Block* block; int count; };
char* __fastcall FUN_00983430(State*, void*, unsigned);
typedef char* (__thiscall *Lookup)(State*, unsigned);
int __fastcall FUN_009C0C50(int);
unsigned char __fastcall FUN_009C0C00(int);
extern int DAT_00B53614[];
// Calculates a date value from its components.
// FUNCTION: 0x009C2A70
void FUN_009C2A70(State* s) {
 if (s->count >= 2) {
  int year = (int)((Value*)((Lookup)FUN_00983430)(s, 0))->FUN_00983A20(s->block);
  int adjusted = (unsigned)year <= 99 ? year + 1900 : year;
  double days = (double)FUN_009C0C50(adjusted);
  double time = 0.0;
  int month = (int)((Value*)((Lookup)FUN_00983430)(s, 1))->FUN_00983A20(s->block);
  if (month) days += DAT_00B53614[month + FUN_009C0C00(adjusted)*12];
  if (s->count >= 3) days += (int)((Value*)((Lookup)FUN_00983430)(s, 2))->FUN_00983A20(s->block) - 1;
  if (s->count >= 4) time = ((Value*)((Lookup)FUN_00983430)(s, 3))->FUN_00983A20(s->block) * 3600000.0 + time;
  if (s->count >= 5) time += ((Value*)((Lookup)FUN_00983430)(s, 4))->FUN_00983A20(s->block) * 60000.0;
  if (s->count >= 6) time += ((Value*)((Lookup)FUN_00983430)(s, 5))->FUN_00983A20(s->block) * 1000.0;
  if (s->count >= 7) time += ((Value*)((Lookup)FUN_00983430)(s, 6))->FUN_00983A20(s->block);
  Value* result = s->result;
  if (result->type >= 5) result->FUN_00983360();
  result->number = days * 86400000.0 + time;
  *(volatile unsigned char*)&result->type = 3;
 } else {
  Value* result = s->result;
  if (result->type >= 5) result->FUN_00983360();
  result->number = 0.0;
  *(volatile unsigned char*)&result->type = 3;
 }
}



