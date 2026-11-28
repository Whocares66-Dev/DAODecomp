#include "GZLibFile.h"

extern "C" int __cdecl inflateEnd(ZStream *);

// From src/ThirdParty_Scaleform/0x00916AE0_FUN_00916AE0.cpp
// FUNCTION: 0x00916AE0
bool GZLibFile::IsValid() throw()
{
    return streamState != 0;
}

// From src/ThirdParty_Scaleform/0x00916AF0_FUN_00916AF0.cpp
// FUNCTION: 0x00916AF0
int GZLibFile::Tell()
{
    if (streamState == 0)
        return -1;
    return streamState->readPosition;
}

// From src/ThirdParty_Scaleform/0x00916B10_FUN_00916B10.cpp
// FUNCTION: 0x00916B10
int GZLibFile::GetLength()
{
    if (!streamState)
        return 0;
    if (streamState->inflateError)
        return 0;
    int pos = streamState->readPosition;
    int result = Seek(0, Seek_End);
    Seek(pos, Seek_Set);
    return result;
}

// From src/ThirdParty_Scaleform/0x00916B50_FUN_00916B50.cpp
// FUNCTION: 0x00916B50
int GZLibFile::GetErrorCode()
{
    if (streamState != 0)
    {
        return streamState->inflateError;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00916B60_FUN_00916B60.cpp
// FUNCTION: 0x00916B60
SInt GZLibFile::SkipBytes(SInt value)
{
    return Seek(value, Seek_Cur);
}

// From src/ThirdParty_Scaleform/0x00916B80_FUN_00916B80.cpp
// FUNCTION: 0x00916B80
int GZLibFile::BytesAvailable()
{
    if (!streamState)
        return 0;
    if (streamState->inflateError)
        return 0;
    int pos = streamState->readPosition;
    int end = Seek(0, Seek_End);
    Seek(pos, Seek_Set);
    return end - pos;
}

// From src/ThirdParty_Scaleform/0x00916D70_FUN_00916D70.cpp
// FUNCTION: 0x00916D70
GZLibFile::GZLibFile(GFile *f) throw() : streamState(0)
{
    if (f && f->IsValid())
    {
        void *p = GMemory::Alloc(sizeof(StreamState));
        streamState = p ? ((StreamState *)p)->FUN_00916BE0(f) : 0;
    }
}

// From src/ThirdParty_Scaleform/0x00916DE0_FUN_00916DE0.cpp
// FUNCTION: 0x00916DE0
const char *GZLibFile::GetFilePath()
{
    StreamState *s = streamState;
    if (s)
        return s->file->GetFilePath();
    return 0;
}

// From src/ThirdParty_Scaleform/0x00917020_FUN_00917020.cpp
// FUNCTION: 0x00917020
SInt GZLibFile::Read(UByte *buffer, SInt size)
{
    if (streamState == 0)
        return -1;
    return streamState->FUN_00916E00(buffer, size);
}

// From src/ThirdParty_Scaleform/0x00917040_FUN_00917040.cpp
// FUNCTION: 0x00917040
SInt GZLibFile::Seek(SInt offsetArg, SInt origin)
{
    int &offset = offsetArg;
    if (!streamState)
        return -1;
    if (streamState->inflateError)
        return streamState->readPosition;
    switch (origin)
    {
    case Seek_End:
        streamState->FUN_00916F80(0x7fffffff);
        if (!offset)
            break;
        offset += streamState->readPosition;
        streamState->FUN_00916F80(offset);
        break;
    case Seek_Cur:
        offset += streamState->readPosition;
    case Seek_Set:
        streamState->FUN_00916F80(offset);
        break;
    }
    return streamState->readPosition;
}

// From src/ThirdParty_Scaleform/0x009170D0_FUN_009170D0.cpp
// FUNCTION: 0x009170D0
bool GZLibFile::Close()
{
    StreamState *s = streamState;
    if (!s)
        return false;
    if (static_cast<unsigned>(s->zStream.avail_in) > 0)
    {
        int pos = s->file->Tell();
        s->file->Seek(pos - s->zStream.avail_in, Seek_Set);
    }
    int result = inflateEnd(&streamState->zStream);
    streamState->file->Close();
    s = streamState;
    if (s)
    {
        if (s->file)
            s->file->Release();
        GMemory::Free(s);
    }
    streamState = 0;
    return result == 0;
}

// From src/ThirdParty_Scaleform/0x00917150_FUN_00917150.cpp
// FUNCTION: 0x00917150
GZLibFile::~GZLibFile() throw()
{
    StreamState *s = streamState;
    if (s)
    {
        if (static_cast<unsigned>(s->zStream.avail_in) > 0)
        {
            int pos = s->file->Tell();
            s->file->Seek(pos - s->zStream.avail_in, Seek_Set);
        }
        inflateEnd(&streamState->zStream);
        s = streamState;
        if (s)
        {
            if (s->file)
                s->file->Release();
            GMemory::Free(s);
        }
    }
}
