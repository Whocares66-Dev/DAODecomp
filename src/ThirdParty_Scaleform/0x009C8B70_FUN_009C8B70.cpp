struct GASValue;
struct Value;
struct FUN_00980C80_owner { void* unk0; void* unk4; unsigned char unk8; void FUN_00980E50(const FUN_00980C80_owner&); };
struct State { void* unk0; void* unk4; unsigned char unk8; };
void __fastcall FUN_009808A0(int* self) throw();
void __fastcall FUN_00980BF0(State* state) throw();
struct GASValue {
 void* unk0; void* unk4; unsigned char unk8;
 void FUN_00980E00(const GASValue*, unsigned char) throw();
 void FUN_00983ED0(const GASValue*) throw();
};
struct Value {
 unsigned char unk0;
 int unk4[3];
 void FUN_00983360() throw();
 void FUN_00983480(const Value*) throw();
 void destroy() { if (unk0 >= 5) FUN_00983360(); }
};
struct GASObject {
 int unk0;
 int* unk4;
 int pad8[14];
 GASValue unk40;
 GASValue unk4C;
 bool vfunction14(int*,int*,GASValue*) throw();
 bool vfunction8(int*,int*,int*) throw();
};
struct GASColorTransformObject {};
struct GASEnvironment {};
template<class T, class E> struct GASPrototype : GASObject { bool FUN_009C8B70(int*,int*,GASValue*); };
// Looks up a color transform property and falls back to the base object.
// FUNCTION: 0x009C8B70
bool GASPrototype<GASColorTransformObject,GASEnvironment>::FUN_009C8B70(int* env, int* name, GASValue* out) {
 int** slot = (int**)(*env + 0x128);
 bool first;
 if (*((unsigned char*)env+4) > 6) first = *slot == (int*)*name;
 else {
  if (((int*)*name)[2] == 0) FUN_009808A0((int*)*name);
  first = (*slot)[2] == ((int*)*name)[2];
 }
 if (!first) {
  slot = (int**)(*env + 0x124);
  bool second;
  if (*((unsigned char*)env+4) > 6) second = *slot == (int*)*name;
  else {
   if (((int*)*name)[2] == 0) FUN_009808A0((int*)*name);
   second = (*slot)[2] == ((int*)*name)[2];
  }
  if (!second) return GASObject::vfunction14(env,name,out);
 }
 Value result;
 result.unk0 = 0;
 *((unsigned char*)&result+1) = 0;
 Value value;
 value.unk0 = 10;
 if (GASObject::vfunction8(env,name,(int*)&result)) value.FUN_00983480(&result);
 if (value.unk0 != 10) ((Value*)out)->FUN_00983480(&value);
 else {
  GASValue state;
  state.FUN_00980E00(&unk40,0);
  if (first) ((FUN_00980C80_owner*)&state)->FUN_00980E50((FUN_00980C80_owner&)unk4C);
  else {
   GASValue temp;
   temp.FUN_00980E00(&unk40,0);
   ((FUN_00980C80_owner*)&state)->FUN_00980E50((FUN_00980C80_owner&)temp);
   FUN_00980BF0((State*)&temp);
  }
  if (!state.unk0) {
   int* parent = unk4;
   if (parent) {
    void* iface = parent + 4;
    bool b = ((bool (__thiscall *)(void*, int*, int*, GASValue*))(*(void***)iface)[13])(iface, env,name,out);
    FUN_00980BF0((State*)&state);
    value.destroy();
    result.destroy();
    return b;
   }
  }
  out->FUN_00983ED0(&state);
  FUN_00980BF0((State*)&state);
 }
 value.destroy();
 result.destroy();
 return true;
}
