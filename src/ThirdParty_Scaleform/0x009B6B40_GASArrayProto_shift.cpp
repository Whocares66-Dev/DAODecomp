#include "GASFnCall.h"

struct CallOperations {
    bool FUN_00982E20(int);
    void FUN_00982E40(const char*, int, int);
};
struct ValueOperations {
    void FUN_00983360();
    void FUN_00983480(const GASValue*);
};
template<class T, class E> class GASPrototype { public: int pad[4]; };
class GArrayOwner { public: char pad[0x34]; GASValue** values; unsigned size; void FUN_009B6A50(); };
class GASArrayObject : public GArrayOwner {};
class GASEnvironment;
class GASArrayProto : public GASPrototype<GASArrayObject, GASEnvironment>, public GASArrayObject { public: static void shift(GASFnCall*); };
// FUNCTION: 0x009B6B40
void GASArrayProto::shift(GASFnCall* fn)
{
    if (!((CallOperations*)fn)->FUN_00982E20(7)) { ((CallOperations*)fn)->FUN_00982E40("Array", 0, 0); return; }
    GASArrayObject* array = fn->unk08 ? (GASArrayObject*)((char*)fn->unk08 - 0x10) : 0;
    if (!array->size) { GASValue* result = (GASValue*)fn->unk04; ((ValueOperations*)result)->FUN_00983360(); result->type = 0; return; }
    {
        GASValue* value = array->values[0];
        if (value) ((ValueOperations*)fn->unk04)->FUN_00983480(value);
        else { GASValue* result = (GASValue*)fn->unk04; ((ValueOperations*)result)->FUN_00983360(); result->type = 0; }
        array->FUN_009B6A50();
    }
}
