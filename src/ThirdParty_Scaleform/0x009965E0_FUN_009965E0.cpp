// Forwards flag cleanup to FUN_00995980 when either low flag bit is set.
void FUN_00995980();

// FUNCTION: 0x009965E0
unsigned int __fastcall FUN_009965E0(unsigned char* object)
{
    if ((object[0x14e] & 3) != 0) {
        FUN_00995980();
        object[0x14e] &= 0xfc;
    }
    return *(unsigned int*)(object + 0x54);
}
