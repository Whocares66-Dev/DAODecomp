struct FaceFXObject { FaceFXObject* FUN_00A0E3C0(int value); };
// Repeatedly applies the operation to the returned object.
// FUNCTION: 0x00A1C540
void FUN_00A1C540(FaceFXObject* object, int value)
{
    object->FUN_00A0E3C0(value)->FUN_00A0E3C0(value + 4)->FUN_00A0E3C0(value + 8);
}
