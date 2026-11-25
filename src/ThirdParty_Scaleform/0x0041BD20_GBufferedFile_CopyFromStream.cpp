#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041BD20
SInt GBufferedFile::CopyFromStream(GFile* stream, SInt count)
{
    UByte buffer[0x4000];
    SInt total = 0;
    while (count) {
        SInt size = 1;
        if (count <= 0x4000)
            size = count;
        SInt read = stream->Read(buffer, size);
        SInt written = 0;
        if (read > 0)
            written = Write(buffer, read);
        total += written;
        count -= written;
        if (written < size)
            break;
    }
    return total;
}
