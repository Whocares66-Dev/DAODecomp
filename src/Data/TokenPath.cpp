#include "SmartData/TokenPath.h"
#include <string.h>

// From src/Data/0x005C6030_SmartData_TokenPath_operator.cpp
// FUNCTION: 0x005C6030
SmartData::TokenPath &SmartData::TokenPath::operator=(const TokenPath &other)
{
    text = other.text;
    for (int i = 0; i < 9; ++i)
    {
        segs[i][0] = other.segs[i][0];
        segs[i][1] = other.segs[i][1];
    }
    for (int i = 0; i < 9; ++i)
    {
        hashes[i] = other.hashes[i];
    }
    count = other.count;
    return *this;
}

// From src/Data/0x005C63F0_SmartData_TokenPath_GetSegment.cpp
// FUNCTION: 0x005C63F0
ECBase::ECString SmartData::TokenPath::GetSegment(unsigned index)
{
    return ECBase::ECString(text.c_str() + segs[index][0], (unsigned)segs[index][1]);
}

// From src/Data/0x005C8070_SmartData_TokenPath_SplitText.cpp
// FUNCTION: 0x005C8070
void SmartData::TokenPath::SplitText(ECBase::ECString *source, unsigned short sep, void *pairs, void *count)
{
    ECBase::ECString *s = source;
    int (*segments)[2] = static_cast<int (*)[2]>(pairs);
    int *c = (int *)count;
    unsigned pos = 0;
    unsigned found = s->find(sep, 0);
    while (found != 0xffffffff)
    {
        if (pos < found)
        {
            int n = *c;
            if (n < 9)
            {
                const int pair[2] = {pos, found - pos};
                memcpy(segments[n], pair, sizeof(pair));
                *c += 1;
            }
        }
        pos = found + 1;
        found = s->find(sep, pos);
    }
    unsigned end = s->size();
    if (pos < end)
    {
        int n = *c;
        if (n < 9)
        {
            segments[n][0] = pos;
            segments[n][1] = end - pos;
            *c += 1;
        }
    }
}

// From src/Data/0x005C80F0_SmartData_TokenPath_TokenPath.cpp
// FUNCTION: 0x005C80F0
SmartData::TokenPath::TokenPath(const ECBase::ECString &path, int separatorMode) : text(path)
{
    int i = 0;
    count = 0;
    SplitText(&text, (unsigned short)separatorMode, segs, &count);
    if ((int)count > 0)
    {
        unsigned *puVar3 = hashes;
        int *piVar5 = &segs[0][1];
        do
        {
            unsigned start = (unsigned)piVar5[-1];
            const wchar_t *data;
            if (start <= text.size())
                data = &text[start];
            else
                data = &text[text.size()];
            unsigned v = Crc32Wide(data, *piVar5);
            *puVar3 = v;
            i = i + 1;
            puVar3 = puVar3 + 1;
            piVar5 = piVar5 + 2;
        } while (i < (int)count);
    }
}
