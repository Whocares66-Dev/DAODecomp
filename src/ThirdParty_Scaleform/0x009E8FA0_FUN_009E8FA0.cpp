void __fastcall FUN_009E82D0(int* self);
void __fastcall FUN_009E8790(int* self);
// FUNCTION: 0x009E8FA0
void __fastcall FUN_009E8FA0(int* self)
{
    int state = self[0x82];
    if (state == 3 || state == 4)
        FUN_009E82D0(self);
    else if (state == 2)
        FUN_009E8790(self);
}
