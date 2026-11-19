namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
    __forceinline const wchar_t* c_str() const {
        return (unsigned)pad[6] >= 8 ? (const wchar_t*)pad[1] : (const wchar_t*)&pad[1];
    }
};
}

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class TokenPath {
public:
    std::wstring text;        // +0x00 (0x1c bytes)
    int unk1C[27];            // +0x1c .. +0x88 (pairs: start, length)
    unsigned count;           // +0x88

    TokenPath(const std::wstring& path, int separatorMode);
    void SplitText(void* text, unsigned short sep, void* pairs, void* count);
};
}

// FUNCTION: 0x005C80F0
SmartData::TokenPath::TokenPath(const std::wstring& path, int separatorMode)
    : text(path)
{
    int i = 0;
    count = 0;
    SplitText(this, (unsigned short)separatorMode, unk1C, &count);
    if ((int)count > 0) {
        unsigned* puVar3 = (unsigned*)((char*)this + 0x64);
        int* piVar5 = &unk1C[1];
        do {
            unsigned start = (unsigned)piVar5[-1];
            const wchar_t* data;
            if (start <= (unsigned)text.pad[5])
                data = text.c_str() + start;
            else
                data = text.c_str() + (unsigned)text.pad[5];
            unsigned v = Crc32Wide((void*)data, *piVar5);
            *puVar3 = v;
            i = i + 1;
            puVar3 = puVar3 + 1;
            piVar5 = piVar5 + 2;
        } while (i < (int)count);
    }
}
