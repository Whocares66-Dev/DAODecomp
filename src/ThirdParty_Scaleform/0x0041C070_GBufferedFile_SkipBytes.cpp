#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041C070
SInt GBufferedFile::SkipBytes(SInt count)
{
    SInt skipped = 0;
    if (BufferMode == ReadBuffer) {
        skipped = DataSize - Pos;
        if (skipped >= count)
            skipped = count;
        Pos += skipped;
        count -= skipped;
    }
    if (count != 0) {
        SInt n = pFile->SkipBytes(count);
        if (n != -1) {
            skipped += n;
            FilePos += n;
        } else if (skipped <= 0) {
            return -1;
        }
    }
    return skipped;
}
