template<class T, class E> class GASPrototype { public: int pad[4]; };
class GASValue { public: unsigned char type; int value; void FUN_00983360(); };
class GASArrayObject { public: char pad[0x34]; GASValue** values; unsigned size; void FUN_009B6000(int, GASValue*); void FUN_009B69D0(int, int); };
class GASEnvironment;
class GASFnCall { public: int unk0; GASValue* result; GASArrayObject* object; char pad[0x10]; int nargs; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); GASValue* FUN_00983430(int); };
class GASArrayProto : public GASPrototype<GASArrayObject, GASEnvironment>, public GASArrayObject { public: static void unshift(GASFnCall*); };
// FUNCTION: 0x009B6BC0
void GASArrayProto::unshift(GASFnCall* fn)
{
    if (!fn->FUN_00982E20(7)) { fn->FUN_00982E40("Array", 0, 0); return; }
    GASArrayObject* array = fn->object ? (GASArrayObject*)((char*)fn->object - 0x10) : 0;
    if (fn->nargs > 0) {
        array->FUN_009B69D0(0, fn->nargs);
        for (int i = 0; i < fn->nargs; ++i)
            array->FUN_009B6000(i, fn->FUN_00983430(i));
    }
    GASValue* result = fn->result;
    unsigned size = array->size;
    if (result->type >= 5) result->FUN_00983360();
    result->value = size;
    result->type = 4;
}
