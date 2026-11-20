extern int* DAT_00BF1490;
struct FeslContext { int FUN_0041FC40(int value); };
namespace DirtySDK { int TagFieldGetNumber(int value, int zero); }

// FUNCTION: 0x00420A30
int __stdcall FUN_00420A30(int param_1)
{
    FeslContext* context = (FeslContext*)param_1;
    int value = context->FUN_0041FC40((int)DAT_00BF1490);
    if (value != 0)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}
