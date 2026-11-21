class GASValue { public: unsigned char type; void FUN_00983360(); void FUN_00983480(const GASValue*); };
class GASArrayObject { public: char pad[0x34]; GASValue** values; unsigned size; };
class GASFnCall { public: int unk0; GASValue* result; GASArrayObject* object; char pad[0x10]; int count; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); };
class Owner { public: char pad[0x38]; unsigned value; void FUN_009B6F70(const void*); };
class GASArrayProto { public: static void push(GASFnCall*); };
class State { public: char* FUN_00983430(unsigned); };
// FUNCTION: 0x009B70B0
void GASArrayProto::push(GASFnCall* fn)
{
    if (!fn->FUN_00982E20(7)) { fn->FUN_00982E40("Array", 0, 0); return; }
    Owner* array = fn->object ? (Owner*)((char*)fn->object - 0x10) : 0;
    for (int i = 0; i < fn->count; ++i) {
        char* value = ((State*)fn)->FUN_00983430(i);
        array->FUN_009B6F70(value);
    }
    GASValue* result = fn->result;
    unsigned value = array->value;
    if (result->type >= 5) result->FUN_00983360();
    *(unsigned*)((char*)result + 4) = value;
    result->type = 4;
}
