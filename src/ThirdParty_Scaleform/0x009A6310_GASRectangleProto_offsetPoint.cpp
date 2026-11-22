#include "GRefCountBaseImpl.h"
#include "GASObjectInterface.h"
#define GASValue GASFnCallValue
#include "GASFnCall.h"  // verified class header (tools/adopt.py)
#undef GASValue

struct GASObject : GRefCountBaseImpl, GASObjectInterface {};
struct GASStringContext;
typedef void (__thiscall *Callback)(void*);
void __stdcall FUN_00416DA0(char*, int, int, Callback);
void __fastcall FUN_0091F990(void*);

// Slot 2 of GASObjectInterface returns the receiver's object type.
typedef int (__thiscall *TypeQuery)(const GASObjectInterface*);
__forceinline int ObjectType(const GASObjectInterface& iface) {
    return (*reinterpret_cast<TypeQuery* const*>(&iface))[2](&iface);
}

struct Value : GASValue {
    Value() throw();
    Value(double v) throw() { *reinterpret_cast<double*>(&data0) = v; type = 3; }
    void FUN_00983480(const Value*) throw();
    double FUN_00983A20(GASEnvironment*) throw();
    GASObject* FUN_00983120(GASEnvironment*) throw();
    __forceinline void SetNumber(double v) {
        Value temp(v);
        FUN_00983480(&temp);
        if (temp.type >= 5) temp.FUN_00983360();
    }
};
Value* __fastcall FUN_00983430(GASFnCall*, void*, unsigned) throw();
bool __fastcall FUN_00982E20(GASFnCall*, void*, int) throw();
void __fastcall FUN_00982E40(GASFnCall*, void*, const char*, int, int) throw();
__forceinline GASStringContext* StringContext(GASFnCall* s) {
    return reinterpret_cast<GASStringContext*>(s->unk18 + 0x78);
}
struct GASNumberCtorFunction { static double NaN() throw(); };
struct GASRectangleObject : GASObject {
    void FUN_009A5FE0(GASStringContext*, Value*) throw();
    void FUN_009A6040(GASStringContext*, Value*) throw();
};
void FUN_009C66E0(GASEnvironment*, GASObject*, Value*) throw();
template<int N> __forceinline void Destroy(Value (&v)[N]) { FUN_00416DA0((char*)v, sizeof(Value), N, (Callback)FUN_0091F990); }
class GASRectangleProto { public: static void offsetPoint(void*); };

// FUNCTION: 0x009A6310
void GASRectangleProto::offsetPoint(void* param) {
    GASFnCall* s = (GASFnCall*)param;
    if (s->unk1C <= 0) return;
    if (!((bool (__thiscall *)(GASFnCall*, int))FUN_00982E20)(s, 17)) {
        ((void (__thiscall *)(GASFnCall*, const char*, int, int))FUN_00982E40)(s, "Rectangle", 0, 0); return;
    }
    GASRectangleObject* self = static_cast<GASRectangleObject*>(reinterpret_cast<GASObjectInterface*>(s->unk08));
    GASObject* obj = ((Value* (__thiscall *)(GASFnCall*, unsigned))FUN_00983430)(s, 0)->FUN_00983120(reinterpret_cast<GASEnvironment*>(s->unk18));
    Value values[4];
    if (!obj) {
        self->FUN_009A5FE0(StringContext(s), values);
        values[0].SetNumber(GASNumberCtorFunction::NaN());
        values[1].SetNumber(GASNumberCtorFunction::NaN());
        self->FUN_009A6040(StringContext(s), values);
        Destroy(values); return;
    }
    Value pt[2];
    FUN_009C66E0(reinterpret_cast<GASEnvironment*>(s->unk18), obj, pt);
    if (ObjectType(*obj) != 16 && (pt[0].type == 0 || pt[1].type == 0)) {
        self->FUN_009A5FE0(StringContext(s), values);
        values[0].SetNumber(GASNumberCtorFunction::NaN());
        values[1].SetNumber(GASNumberCtorFunction::NaN());
        self->FUN_009A6040(StringContext(s), values);
        Destroy(pt); Destroy(values); return;
    } else {
        self->FUN_009A5FE0(StringContext(s), values);
        {
            Value temp(pt[0].FUN_00983A20(reinterpret_cast<GASEnvironment*>(s->unk18)) + values[0].FUN_00983A20(reinterpret_cast<GASEnvironment*>(s->unk18)));
            values[0].FUN_00983480(&temp);
            if (temp.type >= 5) temp.FUN_00983360();
        }
        {
            Value temp(pt[1].FUN_00983A20(reinterpret_cast<GASEnvironment*>(s->unk18)) + values[1].FUN_00983A20(reinterpret_cast<GASEnvironment*>(s->unk18)));
            values[1].FUN_00983480(&temp);
            if (temp.type >= 5) temp.FUN_00983360();
        }
    }
    self->FUN_009A6040(StringContext(s), values);
    Destroy(pt); Destroy(values);
}
