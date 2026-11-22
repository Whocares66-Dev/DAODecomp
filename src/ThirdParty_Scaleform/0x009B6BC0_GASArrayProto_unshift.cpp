#include "GASFnCall.h"
template<class T, class E> class GASPrototype { public: int pad[4]; };
struct CallMethods { bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); GASValue* FUN_00983430(int); }; struct ValueMethods { void FUN_00983360(); };
class GASArrayObject { public: char pad[0x34]; GASValue** values; unsigned size; void FUN_009B6000(int, GASValue*); void FUN_009B69D0(int, int); };
class GASEnvironment;
class GASArrayProto : public GASPrototype<GASArrayObject, GASEnvironment>, public GASArrayObject { public: static void unshift(GASFnCall*); };
// FUNCTION: 0x009B6BC0
void GASArrayProto::unshift(GASFnCall* fn)
{
    if (!((CallMethods*)fn)->FUN_00982E20(7)) { ((CallMethods*)fn)->FUN_00982E40("Array", 0, 0); return; }
    GASArrayObject* object = (GASArrayObject*)fn->unk08;
    GASArrayObject* array = object ? (GASArrayObject*)((char*)object - 0x10) : 0;
    if (fn->unk1C > 0) {
        array->FUN_009B69D0(0, fn->unk1C);
        for (int i = 0; i < fn->unk1C; ++i)
            array->FUN_009B6000(i, ((CallMethods*)fn)->FUN_00983430(i));
    }
    GASValue* result = (GASValue*)fn->unk04;
    unsigned size = array->size;
    if (result->type >= 5) ((ValueMethods*)result)->FUN_00983360();
    *(unsigned*)((char*)result + 4) = size;
    result->type = 4;
}


