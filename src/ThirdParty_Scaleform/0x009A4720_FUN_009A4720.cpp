struct State { int pad[6]; unsigned position; int count; char* FUN_00983430(unsigned); };
struct RefThingCtor { int FUN_00983240(int); };
char* __fastcall FUN_00983430(State*, void*, unsigned);
void __fastcall FUN_00983360(void*);
void FUN_009A42A0(unsigned, int, int);
// Processes the current entry and updates its state.
// FUNCTION: 0x009A4720
void FUN_009A4720(State* p)
{
 if (p->count >= 1) {
  int v = ((RefThingCtor*)p->FUN_00983430(0))->FUN_00983240(p->position);
  FUN_009A42A0(p->position, ((int*)p)[2], v);
  char* t = (char*)((int*)p)[1];
  FUN_00983360(t);
  t[0] = 2; t[4] = 1;
 }
}


