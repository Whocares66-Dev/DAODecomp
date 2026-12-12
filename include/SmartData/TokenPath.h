#pragma once
#include "ECBase/ECString.h"
namespace SmartData
{
class TokenPath
{
  public:
    ECBase::ECString text;
    struct Segment
    {
        int offset;
        int length;
    };
    Segment segs[9];    // +0x1C: up to 9 (offset, length) segment spans
    unsigned hashes[9]; // +0x64: CRC32 hash of each segment
    unsigned count;     // +0x88: number of segments (0..9)
    TokenPath &operator=(const TokenPath &other);
    ECBase::ECString GetSegment(unsigned index) const;
    void SplitText(const ECBase::ECString &source, wchar_t sep, Segment *segments, unsigned int &count);
    // The count constructor of ECDynArray<TokenPath> (0x005C79EF) constructs
    // only the string in its default element. Static storage zeroes the segments.
    TokenPath()
    {
    }
    TokenPath(const ECBase::ECString &path, int separatorMode);
};
} // namespace SmartData
