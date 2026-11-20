// Lazily creates the shared null link function object (FxNullLinkFn) and caches its pointer in a global.

extern void* volatile DAT_00C4BD74;
void* FUN_00A10250();

// FUNCTION: 0x00A10E10
void FUN_00A10E10()
{
    if (DAT_00C4BD74 == 0) {
        DAT_00C4BD74 = FUN_00A10250();
    }
}
