#include "GFile.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0041BE90
void GBufferedFile::FlushBuffer()
{
    switch (BufferMode) {
    case ReadBuffer:
        if ((SInt)(DataSize - Pos) > 0)
            FilePos = pFile->LSeek((SInt)(Pos - DataSize), Seek_Cur);
        DataSize = 0;
        Pos = 0;
        break;
    case WriteBuffer:
        FilePos += pFile->Write(pBuffer, Pos);
        Pos = 0;
        break;
    }
}
