struct State {
 int a,b,c;
 void FUN_00980BA0(void*, unsigned char);
 void FUN_00980BF0();
 void FUN_00980E50(State*);
};
struct GASValue { unsigned char type; GASValue* FUN_00983020(GASValue*, unsigned int); };
struct RefThingCtor { int FUN_00983240(int); };
struct GASFnCall {
 virtual ~GASFnCall();
 int unk04; int unk08; State unk0C; unsigned int unk18; int unk1C, unk20;
 GASFnCall(int, GASValue*, unsigned int, int, int);
};
// Constructs a call context and copies the object state for object values.
// FUNCTION: 0x009316C0
GASFnCall::GASFnCall(int a, GASValue* value, unsigned int flags, int d, int e)
 : unk04(a), unk08(((RefThingCtor*)value)->FUN_00983240(flags))
{
 unk0C.FUN_00980BA0(0,0);
 unk18 = flags; unk1C = d; unk20 = e;
 if (value->type == 8 || value->type == 11) {
  int temp[3];
  unk0C.FUN_00980E50((State*)value->FUN_00983020((GASValue*)temp, flags));
  ((State*)temp)->FUN_00980BF0();
 }
}

