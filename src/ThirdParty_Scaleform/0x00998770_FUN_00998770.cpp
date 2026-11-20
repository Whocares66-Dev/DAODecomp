// Clears bit 5 when bits 1 and 5 are set and the low input flag is clear.
// FUNCTION: 0x00998770
void __fastcall FUN_00998770(void* object, void*, int, int, unsigned char flag) {
 unsigned short* state = (unsigned short*)((char*)object + 0x64);
 if (!(flag & 1)) { unsigned short value = *state;
 if (((unsigned char)(value >> 1) & 1) == 1 && ((unsigned char)(value >> 5) & 1) == 1) *state = value & 0xffdf; }
}
