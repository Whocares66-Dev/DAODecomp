#include "GASFnCall.h"

// Operations not yet exposed by the shared declarations.
class FnCallOps { public: bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); char* FUN_00983430(unsigned); };
class ValueOps { public: void FUN_00983360(); };
class Owner { public: char pad[0x38]; unsigned value; void FUN_009B6F70(const void*); };
class GASArrayProto { public: static void push(GASFnCall*); };
// FUNCTION: 0x009B70B0
void GASArrayProto::push(GASFnCall* fn)
{
    if (!((FnCallOps*)fn)->FUN_00982E20(7)) { ((FnCallOps*)fn)->FUN_00982E40("Array", 0, 0); return; }
    Owner* array = fn->unk08 ? (Owner*)((char*)fn->unk08 - 0x10) : 0;
    for (int i = 0; i < fn->unk1C; ++i) {
        char* value = ((FnCallOps*)fn)->FUN_00983430(i);
        array->FUN_009B6F70(value);
    }
    GASValue* result = (GASValue*)fn->unk04;
    unsigned value = array->value;
    if (result->type >= 5) ((ValueOps*)result)->FUN_00983360();
    *(unsigned*)((char*)result + 4) = value;
    result->type = 4;
}
