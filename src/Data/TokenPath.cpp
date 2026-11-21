#include "../../include/SmartData/TokenPath.h"

class SegmentSink {
public:
    void FUN_004C2540(const wchar_t* text, unsigned length);
};

struct SplitPair {
    int start;
    int length;
    SplitPair(unsigned a, unsigned b) : start(a), length(b) {}
};

unsigned int Crc32Wide(void* data, int length);

// From src/Data/0x005C6030_SmartData_TokenPath_operator.cpp
// FUNCTION: 0x005C6030
void* SmartData::TokenPath::operator=(const TokenPath& other)
{
    text = other.text;
    unk1C[0] = other.unk1C[0];
    unk1C[1] = other.unk1C[1];
    unk1C[2] = other.unk1C[2];
    unk1C[3] = other.unk1C[3];
    unk1C[4] = other.unk1C[4];
    unk1C[5] = other.unk1C[5];
    unk1C[6] = other.unk1C[6];
    unk1C[7] = other.unk1C[7];
    unk1C[8] = other.unk1C[8];
    unk1C[9] = other.unk1C[9];
    unk1C[10] = other.unk1C[10];
    unk1C[11] = other.unk1C[11];
    unk1C[12] = other.unk1C[12];
    unk1C[13] = other.unk1C[13];
    unk1C[14] = other.unk1C[14];
    unk1C[15] = other.unk1C[15];
    unk1C[16] = other.unk1C[16];
    unk1C[17] = other.unk1C[17];
    unk1C[18] = other.unk1C[18];
    unk1C[19] = other.unk1C[19];
    unk1C[20] = other.unk1C[20];
    unk1C[21] = other.unk1C[21];
    unk1C[22] = other.unk1C[22];
    unk1C[23] = other.unk1C[23];
    unk1C[24] = other.unk1C[24];
    unk1C[25] = other.unk1C[25];
    unk1C[26] = other.unk1C[26];
    unk1C[27] = other.unk1C[27];
    return this;
}

// From src/Data/0x005C63F0_SmartData_TokenPath_GetSegment.cpp
// FUNCTION: 0x005C63F0
void* SmartData::TokenPath::GetSegment(void* out, unsigned index)
{
    volatile int tmp = 0;
    wchar_t* base;
    if ((unsigned)text.pad[6] >= 8)
        base = (wchar_t*)text.pad[1];
    else
        base = (wchar_t*)((char*)this + 4);
    ((SegmentSink*)out)->FUN_004C2540(base + segs[index][0], (unsigned)segs[index][1]);
    return out;
}

// From src/Data/0x005C8070_SmartData_TokenPath_SplitText.cpp
// FUNCTION: 0x005C8070
void __stdcall SmartData::TokenPath::SplitText(void* text, unsigned short sep, void* pairs, void* count)
{
    std::wstring* s = (std::wstring*)text;
    SplitPair* p = (SplitPair*)pairs;
    int* c = (int*)count;
    unsigned pos = 0;
    unsigned found = s->find(sep, 0);
    while (found != 0xffffffff) {
        if (pos < found) {
            int n = *c;
            if (n < 9) {
                p[n] = SplitPair(pos, found - pos);
                *c += 1;
            }
        }
        pos = found + 1;
        found = s->find(sep, pos);
    }
    unsigned end = (unsigned)s->pad[5];
    if (pos < end) {
        int n = *c;
        if (n < 9) {
            p[n].start = pos;
            p[n].length = end - pos;
            *c += 1;
        }
    }
}

// From src/Data/0x005C80F0_SmartData_TokenPath_TokenPath.cpp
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

