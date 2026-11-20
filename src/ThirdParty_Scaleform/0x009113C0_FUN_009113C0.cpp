// Logs the deprecation warning for tag 1004 (DefineGradientMapLoader) to the log object at +0x1c.
// Takes two stack arguments (ret 8) and reads only the first.

void FUN_009105B0(int logger, const char* message);

// FUNCTION: 0x009113C0
void __stdcall FUN_009113C0(int param_1, int param_2)
{
    FUN_009105B0(param_1 + 0x1c, "Deprecated tag 1004 - DefineGradientMapLoader encountered, ignored\n");
}
