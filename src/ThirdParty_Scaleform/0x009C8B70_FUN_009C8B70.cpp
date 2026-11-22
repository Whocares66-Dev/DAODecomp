#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
struct GASValue;
struct FUN_00980C80_owner { void* unk0; void* unk4; unsigned char unk8; void FUN_00980E50(const FUN_00980C80_owner&); };
void __fastcall FUN_009808A0(int* self) throw();
void __fastcall FUN_00980BF0(GASValue* state) throw();
struct GASValue {
 void* unk0; void* unk4; unsigned char unk8;
 void FUN_00980E00(const GASValue*, unsigned char) throw();
 void FUN_00983ED0(const GASValue*) throw();
};
void __fastcall FUN_00983480(Value*, void*, const Value*) throw();
__forceinline void CopyValue(Value* out, const Value* value) {
 ((void (__thiscall *)(Value*, const Value*))FUN_00983480)(out, value);
}
__forceinline void DestroyValue(Value* value) {
 if (value->type >= 5) value->FUN_00983360();
}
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
 int resultStorage[4];
 Value& result = *(Value*)resultStorage;
 result.type = 0;
 *((unsigned char*)&result+1) = 0;
 int valueStorage[4];
 Value& value = *(Value*)valueStorage;
 value.type = 10;
 if (GASObject::vfunction8(env,name,(int*)&result)) CopyValue(&value, &result);
 if (value.type != 10) CopyValue((Value*)out, &value);
 else {
  GASValue state;
  state.FUN_00980E00(&unk40,0);
  if (first) ((FUN_00980C80_owner*)&state)->FUN_00980E50((FUN_00980C80_owner&)unk4C);
  else {
   GASValue temp;
   temp.FUN_00980E00(&unk40,0);
   ((FUN_00980C80_owner*)&state)->FUN_00980E50((FUN_00980C80_owner&)temp);
   FUN_00980BF0(&temp);
  }
  if (!state.unk0) {
   int* parent = unk4;
   if (parent) {
    void* iface = parent + 4;
    bool b = ((bool (__thiscall *)(void*, int*, int*, GASValue*))(*(void***)iface)[13])(iface, env,name,out);
    FUN_00980BF0(&state);
    DestroyValue(&value);
    DestroyValue(&result);
    return b;
   }
  }
  out->FUN_00983ED0(&state);
  FUN_00980BF0(&state);
 }
 DestroyValue(&value);
 DestroyValue(&result);
 return true;
}
