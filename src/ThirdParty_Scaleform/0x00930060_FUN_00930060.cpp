struct Entry { void FUN_00983A20(int*); void FUN_00983360(); };
struct State { int unk0; char* unk4; int unk8[4]; int* unk18; char* FUN_00983430(unsigned); };
double __cdecl _CIasin();
// FUNCTION: 0x00930060
void FUN_00930060(State* self) {
    ((Entry*)self->FUN_00983430(0))->FUN_00983A20(self->unk18);
    double result = _CIasin();
    unsigned char* state = (unsigned char*)self->unk4;
    if (*state >= 5)
        ((Entry*)state)->FUN_00983360();
    *state = 3;
    *(double*)(state + 4) = result;
}
