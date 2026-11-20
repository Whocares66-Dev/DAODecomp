struct Object { int pad[0x4D]; unsigned char value; };
// FUNCTION: 0x0092A7C0
float __fastcall FUN_0092A7C0(Object* object)
{
    return (float)object->value * 0.0625f;
}