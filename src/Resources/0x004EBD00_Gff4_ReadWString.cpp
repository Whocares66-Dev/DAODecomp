namespace Gff4 {
void* __cdecl ReadStringAt(void* out, void* base, unsigned int offset);
}

// FUNCTION: 0x004EBD00
namespace Gff4 {
void* __cdecl ReadWString(void* out, void* base, int fieldOffset)
{
    volatile int zero = 0;
    ReadStringAt(out, base, *(unsigned int*)((char*)base + fieldOffset));
    return out;
}
}
