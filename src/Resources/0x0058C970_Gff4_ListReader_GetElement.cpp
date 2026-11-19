namespace Gff4 {
void* __cdecl ReadWString(void* out, void* base, int fieldOffset);

class ListReader {
public:
    void* GetElement(void* out, unsigned int index);
    void* base;
    int fieldBase;
};
}

// FUNCTION: 0x0058C970
void* Gff4::ListReader::GetElement(void* out, unsigned int index)
{
    volatile int local = 0;
    Gff4::ReadWString(out, base, fieldBase + index * 4 + 4);
    return out;
}
