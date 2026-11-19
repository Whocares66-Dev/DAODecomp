#include <string.h>

void __cdecl operator_delete(void* p);
void* __cdecl memcpy(void* dst, const void* src, size_t count);

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder();
    virtual void CharacterData(const wchar_t* text, int count) = 0;
};
}

namespace GraphicsStructures {
class FontBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual void CharacterData(const wchar_t* text, int count);

    void* unk4;
    int pad8[4];
    bool unk18;
    char pad19[0x81c - 0x19];
    wchar_t* unk81C;
    int unk820;
    int unk824;
    bool unk828;
    void* parser;
};
}

// FUNCTION: 0x0055D2D0
void GraphicsStructures::FontBuilderXML2::CharacterData(const wchar_t* text, int count)
{
    if (unk828 == 1)
        return;
    int n = unk820 + count;
    if ((unsigned)unk824 <= (unsigned)(n + 1)) {
        unsigned int sz = (unsigned)(n * 2 + 2);
        if (sz < 0x1000)
            sz = 0x1000;
        wchar_t* dst = new wchar_t[sz];
        wchar_t* src = unk81C;
        unk824 = sz;
        if (src != 0) {
            memcpy(dst, src, unk820 * 2);
            operator_delete(unk81C);
        }
        unk81C = dst;
    }
    memcpy(unk81C + unk820, text, count * 2);
    unk820 += count;
    unk81C[unk820] = 0;
}
