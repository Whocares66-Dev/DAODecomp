#include <stddef.h>

namespace std {
struct wstring {
    wstring();
    wstring(const wstring& other) throw();
};
}

namespace Stub {
int* __stdcall GetQword_0x0(void* out);
}

namespace Gff4 {
void* __cdecl ReadWString(void* out, void* base, int fieldOffset);

struct StructReader {
    unsigned int unk0;
    unsigned int unk4;
    void* dataPtr;
    void* ReadWString(void* out, void* field, void* defaultText);
};
}

// FUNCTION: 0x004EBF00
void* Gff4::StructReader::ReadWString(void* out, void* field, void* defaultText)
{
    unsigned int local[2];
    local[0] = 0;
    if (field != 0) {
        int* p = Stub::GetQword_0x0(&local[0]);
        int* q = (int*)*p;
        char* base = (char*)q + *(int*)((char*)q + 0x18);
        int off = *(int*)((char*)field + 8) + *(int*)((char*)this + 0xC) - (int)base;
        Gff4::ReadWString(out, base, off);
        return out;
    }
    std::wstring* dst = (std::wstring*)out;
    dst->std::wstring::wstring(*(std::wstring*)defaultText);
    return out;
}
