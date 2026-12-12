#include "PCH/DataPCH.h"
#include "SmartData/TokenPath.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x005C8070
void SmartData::TokenPath::SplitText(const ECBase::ECString &source, wchar_t sep, Segment *segments,
                                     unsigned int &count)
{
    unsigned pos = 0;
    unsigned found = source.find(sep, 0);
    while (found != 0xffffffff)
    {
        if (pos < found)
        {
            int n = count;
            if (n < 9)
            {
                const Segment segment = {pos, found - pos};
                segments[n] = segment;
                ++count;
            }
        }
        pos = found + 1;
        found = source.find(sep, pos);
    }
    unsigned end = source.size();
    if (pos < end)
    {
        int n = count;
        if (n < 9)
        {
            segments[n].offset = pos;
            segments[n].length = end - pos;
            ++count;
        }
    }
}

// FUNCTION: 0x005C80F0
SmartData::TokenPath::TokenPath(const ECBase::ECString &path, int separatorMode) : text(path)
{
    count = 0;
    SplitText(text, static_cast<wchar_t>(separatorMode), segs, count);
    for (int i = 0; i < static_cast<int>(count); ++i)
    {
        unsigned start = segs[i].offset;
        const wchar_t *data;
        if (start <= text.size())
            data = &text[start];
        else
            data = &text[text.size()];
        hashes[i] = Crc32Wide(data, segs[i].length);
    }
}
