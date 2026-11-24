#include "gfx/GFile.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLoader.h"
#include "gfx/GFxLog.h"

// FUNCTION: 0x00915EA0
GFxStream::GFxStream(GFile* inputArg, GFxLog *logArg, GFxParseControl *parseControlArg) throw()
{
    BufferSize = sizeof(BuiltinBuffer);
    pBuffer = BuiltinBuffer;

    Initialize(inputArg, logArg, parseControlArg);
}

// FUNCTION: 0x00915F10
GFxStream::GFxStream(const UByte* bufferArg, UInt bufSizeArg, GFxLog *logArg, GFxParseControl *parseControlArg) throw()
{
    pBuffer = const_cast<UByte*>(bufferArg);
    if (pBuffer)
    BufferSize = bufSizeArg;
    else
    BufferSize = 0;

    Initialize(NULL, logArg, parseControlArg);

    DataSize = BufferSize;
    FilePos = BufferSize;
}

// FUNCTION: 0x00915B60
GFxStream::~GFxStream() throw()
{
}

// FUNCTION: 0x00915EF0 GFxStream::`scalar deleting destructor'
