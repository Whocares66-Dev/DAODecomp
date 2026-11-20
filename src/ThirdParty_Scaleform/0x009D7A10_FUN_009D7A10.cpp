// Writes a 32-bit value as four bytes into paged storage.
// FUNCTION: 0x009D7A10
void __fastcall FUN_009D7A10(void* self, void*, unsigned int pos, unsigned int value)
{

    (*(unsigned char***)((char*)*(void**)self + 12))[pos >> 12][pos & 0xfff] = (unsigned char)value;
    (*(unsigned char***)((char*)*(void**)self + 12))[(pos + 1) >> 12][(pos + 1) & 0xfff] = (unsigned char)(value >> 8);
    (*(unsigned char***)((char*)*(void**)self + 12))[(pos + 2) >> 12][(pos + 2) & 0xfff] = (unsigned char)(value >> 16);
    (*(unsigned char***)((char*)*(void**)self + 12))[(pos + 3) >> 12][(pos + 3) & 0xfff] = (unsigned char)(value >> 24);
}


