template<class T, class E> class GASPrototype { public: int pad[4]; };
class GASValue { public: unsigned char type; void FUN_00983360(); void FUN_00983480(const GASValue*); };
class GArrayOwner { public: char pad[0x34]; GASValue** values; unsigned size; void FUN_009B6A50(); };
class GASArrayObject : public GArrayOwner {};
class GASEnvironment;
class GASFnCall { public: int unk0; GASValue* result; GASArrayObject* object; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); };
class GASArrayProto : public GASPrototype<GASArrayObject, GASEnvironment>, public GASArrayObject { public: static void shift(GASFnCall*); };
// FUNCTION: 0x009B6B40
void GASArrayProto::shift(GASFnCall* fn)
{
    if (!fn->FUN_00982E20(7)) { fn->FUN_00982E40("Array", 0, 0); return; }
    GASArrayObject* array = fn->object ? (GASArrayObject*)((char*)fn->object - 0x10) : 0;
    if (!array->size) { GASValue* result = fn->result; result->FUN_00983360(); result->type = 0; return; }
    {
        GASValue* value = array->values[0];
        if (value) fn->result->FUN_00983480(value);
        else { GASValue* result = fn->result; result->FUN_00983360(); result->type = 0; }
        array->FUN_009B6A50();
    }
}

