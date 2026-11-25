#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041C0D0
SInt GBufferedFile::BytesAvailable()
{
    SInt n = pFile->BytesAvailable();
    switch (BufferMode) {
    case ReadBuffer: n += DataSize - Pos; break;
    case WriteBuffer: n -= Pos; if (n < 0) n = 0; break;
    }
    return n;
}
