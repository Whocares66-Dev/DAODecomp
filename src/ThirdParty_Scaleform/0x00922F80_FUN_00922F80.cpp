// Candidate for 0x00922F80 FUN_00922F80. Check: python tools/daocheck.py <this file>
// Original: fldz; out = [esp+4]; four float zero stores; ret 8 (two stack args, ecx unused).

// FUNCTION: 0x00922F80
void __stdcall FUN_00922F80(float* out, int unused)
{
    out[0] = 0.0;
    out[1] = 0.0;
    out[2] = 0.0;
    out[3] = 0.0;
}
