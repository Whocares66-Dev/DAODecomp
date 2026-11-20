void __fastcall FUN_009EDB60(void*, int, float*, float*, float, float*, char);
void __fastcall FUN_009EE090(void*, int, float*, float*, float, float*, char);
// Selects a processing routine based on the selected mode.
// FUNCTION: 0x009EE6B0
void __fastcall FUN_009EE6B0(int* self, int unused, float* a, float* b, float c, float* d, char e)
{
    int mode = e ? self[2] : self[1];
    if (mode >= 0) {
        if (mode > 1) { if (mode == 2) FUN_009EE090(self, (int)b, a, b, c, d, e); }
        else FUN_009EDB60(self, (int)a, a, b, c, d, e);
    }
}

