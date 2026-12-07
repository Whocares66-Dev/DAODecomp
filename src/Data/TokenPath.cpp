#include "PCH/DataPCH.h"
#include "SmartData/TokenPath.h"
#include "ECBase/ECString.h"
#include <string.h>

// FUNCTION: 0x005C8070
void SmartData::TokenPath::SplitText(ECBase::ECString *source, unsigned short sep, void *pairs, unsigned int *count)
{
    ECBase::ECString *s = source;
    int (*segments)[2] = static_cast<int (*)[2]>(pairs);
    unsigned int *c = count;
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
