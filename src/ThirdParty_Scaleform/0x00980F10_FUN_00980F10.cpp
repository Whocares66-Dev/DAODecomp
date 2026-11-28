struct Object
{
    int pad[12];
    int unk30;
};
class FUN_00980F10Class
{
  public:
    Object *object;
    bool FUN_00980D10();
    int FUN_00980F10(int value);
};
// Tests whether the object is present or has the requested value.
// FUNCTION: 0x00980F10
int FUN_00980F10Class::FUN_00980F10(int value)
{
    if (!value)
        return object != 0;
    if (FUN_00980D10() && object->unk30 == value)
        return 1;
    return 0;
}
