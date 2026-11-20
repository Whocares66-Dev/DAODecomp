float FUN_00920110(float);
int FUN_00990C10(int);

// Updates the scaled value and its flag.
// FUNCTION: 0x00991400
void __fastcall FUN_00991400(char* self, void*, float value)
{
    if (value == 1.0f) {
        self[0x14e] &= ~4;
        *(short*)(self + 0x14a) = (short)FUN_00990C10(1);
    } else {
        self[0x14e] |= 4;
        float result = FUN_00920110(value);
        *(unsigned short*)(self + 0x14a) = (unsigned int)result;
    }
}




