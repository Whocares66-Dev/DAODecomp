#include "GRefCountBaseImpl.h"
#include "GASObjectInterface.h"

struct GASObject : GRefCountBaseImpl, GASObjectInterface {};
struct GASFnCall;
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
struct GASFnCall {
    int unk0; GASValue* result;
    GASObjectInterface* object;
    char padC[12];
    GASEnvironment* context; int count;
    Value* FUN_00983430(unsigned) throw();
    bool FUN_00982E20(int) throw();
    void FUN_00982E40(const char*, int, int) throw();
    __forceinline GASStringContext* StringContext() { return reinterpret_cast<GASStringContext*>((char*)context + 0x78); }
};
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
    if (s->count <= 0) return;
    if (!s->FUN_00982E20(17)) {
        s->FUN_00982E40("Rectangle", 0, 0); return;
    }
    GASRectangleObject* self = static_cast<GASRectangleObject*>(s->object);
    GASObject* obj = s->FUN_00983430(0)->FUN_00983120(s->context);
    Value values[4];
    if (!obj) {
        self->FUN_009A5FE0(s->StringContext(), values);
        values[0].SetNumber(GASNumberCtorFunction::NaN());
        values[1].SetNumber(GASNumberCtorFunction::NaN());
        self->FUN_009A6040(s->StringContext(), values);
        Destroy(values); return;
    }
    Value pt[2];
    FUN_009C66E0(s->context, obj, pt);
    if (ObjectType(*obj) != 16 && (pt[0].type == 0 || pt[1].type == 0)) {
        self->FUN_009A5FE0(s->StringContext(), values);
        values[0].SetNumber(GASNumberCtorFunction::NaN());
        values[1].SetNumber(GASNumberCtorFunction::NaN());
        self->FUN_009A6040(s->StringContext(), values);
        Destroy(pt); Destroy(values); return;
    } else {
        self->FUN_009A5FE0(s->StringContext(), values);
        {
            Value temp(pt[0].FUN_00983A20(s->context) + values[0].FUN_00983A20(s->context));
            values[0].FUN_00983480(&temp);
            if (temp.type >= 5) temp.FUN_00983360();
        }
        {
            Value temp(pt[1].FUN_00983A20(s->context) + values[1].FUN_00983A20(s->context));
            values[1].FUN_00983480(&temp);
            if (temp.type >= 5) temp.FUN_00983360();
        }
    }
    self->FUN_009A6040(s->StringContext(), values);
    Destroy(pt); Destroy(values);
}
