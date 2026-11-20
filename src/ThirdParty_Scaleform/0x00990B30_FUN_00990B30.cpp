// Forwards initialization of the two flag bytes at offsets 0x14D and 0x14E.
// FUNCTION: 0x00990B30
void __fastcall FUN_00990B30(unsigned char* object)
{
    if ((object[0x14D] & 1) == 0) {
        object[0x14D] = object[0x14D] | 1;
        object[0x14E] = object[0x14E] | 2;
    }
}
