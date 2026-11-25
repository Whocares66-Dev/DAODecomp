#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041C2C0
bool GBufferedFile::Close()
{
    switch (BufferMode) {
    case ReadBuffer: BufferMode = NoBuffer; break;
    case WriteBuffer: FlushBuffer(); break;
    }
    return pFile->Close();
}
