extern char DAT_00adef14;

namespace Gff4 {
void* ReadStringPtrAt(void* base, int offset);
}

// FUNCTION: 0x00456140
void* Gff4::ReadStringPtrAt(void* base, int offset)
{
    int v = *(int*)((char*)base + offset);
    if (v != -1) {
        return (char*)base + v + 4;
    }
    return &DAT_00adef14;
}
