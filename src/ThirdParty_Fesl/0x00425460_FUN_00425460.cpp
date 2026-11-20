extern int* DAT_00BF148C;
struct FeslContext { int FUN_0041FC40(int value); };
namespace DirtySDK { int TagFieldGetNumber(int value, int zero); }

// FUNCTION: 0x00425460
int __stdcall FUN_00425460(int param_1)
{
    FeslContext* context = (FeslContext*)param_1;
    int value = context->FUN_0041FC40((int)DAT_00BF148C);
    if (value != 0)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}
