template<class T, class E> class GASPrototype { public: int pad[4]; };
class GASValue { public: unsigned char type; void FUN_00983360(); void FUN_00983480(const GASValue*); };
class GASArrayObject { public: char pad[0x34]; GASValue** values; unsigned size; void FUN_009B68B0(); };
class GASEnvironment;
class GASFnCall { public: int unk0; GASValue* result; GASArrayObject* object; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); };
bool __fastcall FUN_00982E20(void*, void*, int);
class GASArrayProto : public GASPrototype<GASArrayObject, GASEnvironment>, public GASArrayObject { public: static void pop(GASFnCall*); };
// FUNCTION: 0x009B6AC0
void GASArrayProto::pop(GASFnCall* fn)
{
    if (!fn->FUN_00982E20(7)) { fn->FUN_00982E40("Array", 0, 0); return; }
    GASArrayObject* array = fn->object ? (GASArrayObject*)((char*)fn->object - 0x10) : 0;
    if (array->size) {
        GASValue* value = array->values[array->size - 1];
        if (value) fn->result->FUN_00983480(value);
        else { GASValue* result = fn->result; result->FUN_00983360(); result->type = 0; }
        array->FUN_009B68B0();
    } else { GASValue* result = fn->result; result->FUN_00983360(); result->type = 0; }
}

