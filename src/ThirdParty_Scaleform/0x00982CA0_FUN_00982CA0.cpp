struct ScaleformTarget {};
struct ScaleformOwner { int Method(ScaleformTarget*); };
ScaleformTarget* __fastcall FUN_00930D10(char* object);
struct RefThingCtor { unsigned char tag; unsigned char pad1, pad2, pad3; ScaleformOwner* value; int FUN_00982CA0(char* param); };
// Forwards the argument through the stored owner when the tag and pointers are valid.
// FUNCTION: 0x00982CA0
int RefThingCtor::FUN_00982CA0(char* param)
{
    if (tag == 7 && param && value) {
        ScaleformTarget* result = FUN_00930D10(param);
        return value->Method(result);
    }
    return 0;
}
