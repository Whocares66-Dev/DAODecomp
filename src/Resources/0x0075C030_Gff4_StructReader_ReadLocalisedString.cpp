namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
}

namespace LocalisedString {
void* __cdecl ReadGFF4(void* out, const void* base, int offset);
}

namespace Gff4 {
struct StructReader {
    int unk00;
    int unk04;
    int unk08;
    void* dataPtr;
    void* GetQword_0x0(unsigned int* out);
    void* ReadLocalisedString(void* out, const void* descriptor, const void* defaultValue);
};
}

// FUNCTION: 0x0075C030
void* Gff4::StructReader::ReadLocalisedString(void* out, const void* descriptor, const void* defaultValue)
{
    unsigned int local[2];
    local[0] = 0;
    if (descriptor != 0) {
        unsigned int* pp = (unsigned int*)GetQword_0x0(local);
        unsigned int* obj = (unsigned int*)*pp;
        char* base = (char*)obj + *(int*)((char*)obj + 0x18);
        int offset = *(int*)((const char*)descriptor + 8) + (int)dataPtr - (int)base;
        LocalisedString::ReadGFF4(out, base, offset);
        return out;
    }
    unsigned char* o = (unsigned char*)out;
    const unsigned char* d = (const unsigned char*)defaultValue;
    o[0] = d[0];
    *(int*)(o + 4) = *(const int*)(d + 4);
    ((std::wstring*)(o + 8))->std::wstring::wstring(*(const std::wstring*)(d + 8));
    o[0x24] = d[0x24];
    o[0x25] = d[0x25];
    o[0x26] = d[0x26];
    return out;
}
