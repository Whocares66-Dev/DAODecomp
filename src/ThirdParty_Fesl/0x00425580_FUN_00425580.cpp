extern int DAT_00AE1BA4;

// Initializes the FESL object fields and installs its vftable.
// FUNCTION: 0x00425580
void __fastcall FUN_00425580(unsigned char* self)
{
    self[4] = 0;
    *(int*)(self + 0x88) = 0;
    *(int*)(self + 0x8c) = 0;
    *(int*)(self + 0x90) = 0;
    *(int*)(self + 0x94) = 0;
    self[0xb8] = 0;
    self[0xdd] = 0;
    *(int*)(self + 0x9c) = 0;
    *(int*)(self + 0xa0) = 0;
    *(int*)(self + 0xa4) = 0;
    self[0xa8] = 0;
    *(int*)self = (int)&DAT_00AE1BA4;
}
