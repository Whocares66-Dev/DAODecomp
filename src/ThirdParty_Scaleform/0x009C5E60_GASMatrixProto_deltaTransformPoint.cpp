// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new>
#include <stddef.h>
void* FUN_00416D80(unsigned);
void __stdcall FUN_00416DA0(char*, int, int, void (__thiscall *)(void*));
void __fastcall FUN_0091F990(void*);
struct Input { char pad[0x78]; int* unk78; };
#pragma pack(push,4)
struct GASValue {
 unsigned char type; double value; int pad;
 GASValue() throw() : type(0) {}

 void FUN_00983360();
 void FUN_0092FAB0(Input*, GASValue*);
 void FUN_009842C0(Input*, GASValue*);
 void FUN_00984200(void*);
 GASValue* FUN_00983430(unsigned);
 void* FUN_00983120(Input*);
 void FUN_00983480(const GASValue*);
};
#pragma pack(pop)
struct GASObjectInterface { virtual void f0(); virtual void f1(); virtual int GetType(); };
struct GASPointObject { char pad[8]; struct Dispatch { void* a; void (__fastcall *release)(GASPointObject*, int); }* unk8; int padC; GASObjectInterface iface; char pad14[0x1c]; GASPointObject(Input*) throw(); void FUN_009C6730(int**, GASValue*); void FUN_009C6770(int**, GASValue*); };
struct GMatrix2D { float M[2][3]; };
struct GASMatrixObject { GMatrix2D* FUN_009C4CB0(GMatrix2D*, Input*); };
struct GASFnCall { int unk0; GASValue* result; char* object; int pad[3]; Input* env; int nargs; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); GASValue* FUN_00983430(unsigned); };
class GASMatrixProto { public: static void deltaTransformPoint(GASFnCall*); };
// FUNCTION: 0x009C5E60
void GASMatrixProto::deltaTransformPoint(GASFnCall* fn) {
 if (!fn->FUN_00982E20(15)) { fn->FUN_00982E40("Matrix",0,0); return; }
 if (fn->object) {
  GASMatrixObject* self = (GASMatrixObject*)(fn->object - 16);
  if (self && fn->nargs > 0) {
   GASPointObject* point = (GASPointObject*)fn->FUN_00983430(0)->FUN_00983120(fn->env);
   if (point && point->iface.GetType() == 16) {
    GMatrix2D m; self->FUN_009C4CB0(&m, fn->env);
    GASValue input[2]; point->FUN_009C6730(&fn->env->unk78, input);
    void* mem = FUN_00416D80(0x30);
    GASPointObject* result = mem ? new(mem) GASPointObject(fn->env) : 0;
    GASValue output[2];
    GASValue temp; temp.type = 3; temp.value = m.M[0][0]; temp.FUN_0092FAB0(fn->env, &input[0]);
    { GASValue v; v.type=3; v.value=m.M[0][1]; output[0].FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    output[0].FUN_0092FAB0(fn->env, &input[1]); output[0].FUN_009842C0(fn->env, &temp);
    { GASValue v; v.type=3; v.value=m.M[1][0]; temp.FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    temp.FUN_0092FAB0(fn->env, &input[0]);
    { GASValue v; v.type=3; v.value=m.M[1][1]; output[1].FUN_00983480(&v); if (v.type >= 5) v.FUN_00983360(); }
    output[1].FUN_0092FAB0(fn->env, &input[1]); output[1].FUN_009842C0(fn->env, &temp);
    result->FUN_009C6770(&fn->env->unk78, output); fn->result->FUN_00984200(result);
    if (temp.type >= 5) temp.FUN_00983360();
    FUN_00416DA0((char*)output, 16, 2, (void (__thiscall *)(void*))FUN_0091F990);
    if (result) result->unk8->release(result,0);
    FUN_00416DA0((char*)input, 16, 2, (void (__thiscall *)(void*))FUN_0091F990);
   }
  }
 }
}

