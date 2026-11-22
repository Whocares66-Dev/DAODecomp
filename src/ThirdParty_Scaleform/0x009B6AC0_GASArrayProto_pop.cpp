#include "GASFnCall.h"  // verified class header (tools/adopt.py)
template<class T, class E> class GASPrototype { public: int pad[4]; };
class GASArrayObject { public: char pad[0x34]; GASValue** values; unsigned size; void FUN_009B68B0(); };
class GASEnvironment;
bool __fastcall FUN_00982E20(GASFnCall*, void*, int);
struct FUN_00982E40 { void Run(const char*, int, int); };
void __fastcall FUN_00983360(GASValue*);
void __fastcall FUN_00983480(GASValue*, void*, const GASValue*);
class GASArrayProto : public GASPrototype<GASArrayObject, GASEnvironment>, public GASArrayObject { public: static void pop(GASFnCall*); };
// FUNCTION: 0x009B6AC0
void GASArrayProto::pop(GASFnCall* fn)
{
    if (!((bool (__thiscall *)(GASFnCall*, int))FUN_00982E20)(fn, 7)) { ((FUN_00982E40*)fn)->Run("Array", 0, 0); return; }
    GASArrayObject* array = fn->unk08 ? (GASArrayObject*)((char*)fn->unk08 - 0x10) : 0;
    if (array->size) {
        GASValue* value = array->values[array->size - 1];
        if (value) ((void (__thiscall *)(GASValue*, const GASValue*))FUN_00983480)((GASValue*)fn->unk04, value);
        else { GASValue* result = (GASValue*)fn->unk04; FUN_00983360(result); result->type = 0; }
        array->FUN_009B68B0();
    } else { GASValue* result = (GASValue*)fn->unk04; FUN_00983360(result); result->type = 0; }
}
