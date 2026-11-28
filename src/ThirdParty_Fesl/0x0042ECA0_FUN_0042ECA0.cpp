struct FeslObject
{
    int FUN_0042E1F0(int a, int b, int c, int d, int e);
};
extern FeslObject *DAT_00C1DA08;
void FUN_0042E130();

// Forwards five arguments to the lazily initialized Fesl object.
// FUNCTION: 0x0042ECA0
int FUN_0042ECA0(int a, int b, int c, int d, int e)
{
    if (DAT_00C1DA08 == 0)
    {
        FUN_0042E130();
    }
    FeslObject *object = DAT_00C1DA08;
    object->FUN_0042E1F0(a, b, c, d, e);
    return (int)object;
}
