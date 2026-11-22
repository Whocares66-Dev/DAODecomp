class TextRef { public: int value; bool FUN_0091F920(const char*); };
#pragma pack(push, 4)
class GASValue;
class Value { public: unsigned char type, unk1, unk2, unk3; double number; void FUN_00983360(); void FUN_00983480(const GASValue&); };
class GASValue { public: unsigned char type, unk1, unk2, unk3; double number; int extra; GASValue(int*); void FUN_00983ED0(const GASValue*); };
#pragma pack(pop)
class FUN_0091F9D0_type { public: void Set(double); };
void FUN_009BF800(); void FUN_009BFA00(); void FUN_009BF500();
class GASObject { public: int pad[16]; bool vfunction7(char*, TextRef*, GASValue*); };
class GASMouseCtorFunction : public GASObject { public: GASValue field40; bool FUN_009BFB40(char*, TextRef*, GASValue*); };
// Looks up mouse constants and functions, forwarding other properties to GASObject.
// FUNCTION: 0x009BFB40
bool GASMouseCtorFunction::FUN_009BFB40(char* context, TextRef* name, GASValue* result)
{
    char* data = *(char**)(context+0x78);
    if (data[0x294] == 1) {
        int key = name->value;
        if (key == *(int*)(data+0x1f4)) { result->FUN_00983ED0(&field40); return true; }
        if (key == *(int*)(data+0x1f8)) {
            if (result->type >= 5) ((Value*)result)->FUN_00983360();
            result->number = 1.0; result->type = 3;
            return GASObject::vfunction7(context, name, result);
        }
        if (key == *(int*)(data+0x1fc)) {
            if (result->type >= 5) ((Value*)result)->FUN_00983360();
            result->number = 2.0; result->type = 3;
            return GASObject::vfunction7(context, name, result);
        }
        if (key == *(int*)(data+0x200)) ((FUN_0091F9D0_type*)result)->Set(3.0);
        else if (key == *(int*)(data+0x204)) ((FUN_0091F9D0_type*)result)->Set(0.0);
        else if (key == *(int*)(data+0x208)) ((FUN_0091F9D0_type*)result)->Set(1.0);
        else if (key == *(int*)(data+0x20c)) ((FUN_0091F9D0_type*)result)->Set(2.0);
        else if (name->FUN_0091F920("getTopMostEntity")) {
            int temp[4]; ((Value*)result)->FUN_00983480(((GASValue*)temp)->GASValue::GASValue((int*)FUN_009BF800)); if (((Value*)temp)->type >= 5) ((Value*)temp)->FUN_00983360(); return true;
        } else if (name->FUN_0091F920("getPosition")) {
            int temp[4]; ((Value*)result)->FUN_00983480(((GASValue*)temp)->GASValue::GASValue((int*)FUN_009BFA00)); if (((Value*)temp)->type >= 5) ((Value*)temp)->FUN_00983360(); return true;
        } else if (name->FUN_0091F920("getButtonsState")) {
            int temp[4]; ((Value*)result)->FUN_00983480(((GASValue*)temp)->GASValue::GASValue((int*)FUN_009BF500)); if (((Value*)temp)->type >= 5) ((Value*)temp)->FUN_00983360(); return true;
        }
    }
    return GASObject::vfunction7(context, name, result);
}
