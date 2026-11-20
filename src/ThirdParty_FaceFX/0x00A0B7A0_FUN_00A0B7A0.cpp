extern void* volatile DAT_00C4BD4C;
void* FUN_00A0B6F0();
class FxAnimSet { public: static void vfunction1(); };
// FUNCTION: 0x00A0B7A0
void FxAnimSet::vfunction1() {
    if (DAT_00C4BD4C == 0) DAT_00C4BD4C = FUN_00A0B6F0();
}
