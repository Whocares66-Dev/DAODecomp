#ifndef INC_GFXSTREAM_H
#define INC_GFXSTREAM_H

#include "GTLTypes.h"

#include "GRenderer.h"

#include "GFxLog.h"
#include "GFxString.h"

#include "GFxTags.h"

class GFxStream;

class GFile;
class GColor;
class GFxParseControl;

struct GFxTagInfo
{
    GFxTagType TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

class GFxStream : public GFxLogBase<GFxStream>
{
  public:
    GFxStream(GFile *pinput, GFxLog *plog, GFxParseControl *pparseControl) throw();
    GFxStream(const UByte *pbuffer, UInt bufSize, GFxLog *plog, GFxParseControl *pparseControl) throw();
    ~GFxStream() throw();

    void Initialize(GFile *pinput, GFxLog *plog, GFxParseControl *pparseControl);

    void Align()
    {
        UnusedBits = 0;
    }

    UInt ReadUInt(UInt bitcount);
    SInt ReadSInt(UInt bitcount);

    UInt ReadUInt1();

    GINLINE UByte ReadU8();
    GINLINE SInt8 ReadS8();
    GINLINE UInt16 ReadU16();
    GINLINE SInt16 ReadS16();
    GINLINE UInt32 ReadU32();
    GINLINE SInt32 ReadS32();
    GINLINE Float ReadFloat();

    GINLINE bool ReadU32(UInt32 *);

    GINLINE int Tell();
    int GetTagEndPosition();
    void SetPosition(int pos);

    GFxTagType OpenTag();
    GFxTagType OpenTag(GFxTagInfo *ptagInfo);
    void CloseTag();

    GINLINE UInt ReadVariableCount();

    GINLINE GFile *GetUnderlyingFile();

    char *ReadString();

    char *ReadStringWithLength();

    void SyncFileStream();

    GFxString &GetFileName()
    {
        return FileName;
    }

    void ReadMatrix(GRenderer::Matrix *pm);
    void ReadCxformRgb(GRenderer::Cxform *pcxform);
    void ReadCxformRgba(GRenderer::Cxform *pcxform);
    void ReadRect(GRectF *pr);
    void ReadPoint(GPointF *ppt);

    void ReadRgb(GColor *pc);
    void ReadRgba(GColor *pc);

    SInt ReadToBuffer(UByte *pdestBuf, UInt sz);

    GFxLog *GetLog() const;
    bool IsVerboseParse() const;
    bool IsVerboseParseShape() const;
    bool IsVerboseParseMorphShape() const;
    bool IsVerboseParseAction() const;

#ifdef GFC_NO_FXPLAYER_VERBOSE_PARSE
    void LogTagBytes()
    {
    }

    void LogParseClass(GColor color)
    {
        GUNUSED(color);
    }
    void LogParseClass(const GRectF &rect)
    {
        GUNUSED(rect);
    }
    void LogParseClass(const GRenderer::Cxform &cxform)
    {
        GUNUSED(cxform);
    }
    void LogParseClass(const GRenderer::Matrix &matrix)
    {
        GUNUSED(matrix);
    }
#else

    void LogTagBytes();

    void LogParseClass(GColor color);
    void LogParseClass(const GRectF &rect);
    void LogParseClass(const GRenderer::Cxform &cxform);
    void LogParseClass(const GRenderer::Matrix &matrix);
#endif

    GFxParseControl *GetParseControl() const
    {
        return pParseControl;
    }

  private:
    GFxLog *pLog;
    GFxParseControl *pParseControl;

    UInt ParseFlags;

    GPtr<GFile> pInput;

    UByte CurrentByte;
    UByte UnusedBits;
    GFxString FileName;

    enum
    {
        Stream_TagStackSize = 2,
        Stream_BufferSize = 512,
    };

    int TagStack[Stream_TagStackSize];
    UInt TagStackEntryCount;

    UInt Pos;
    UInt DataSize;
    UInt FilePos;
    UByte *pBuffer;
    UInt BufferSize;
    UByte BuiltinBuffer[Stream_BufferSize];

    GINLINE bool EnsureBufferSize1();

    GINLINE bool EnsureBufferSize(SInt size);

    bool PopulateBuffer(SInt size);
    bool PopulateBuffer1();
};

bool GFxStream::EnsureBufferSize1()
{
    Align();
    if (((SInt)DataSize - (SInt)Pos) < 1)
        return PopulateBuffer1();
    return true;
}

bool GFxStream::EnsureBufferSize(SInt sizeArg)
{
    Align();
    if (((SInt)DataSize - (SInt)Pos) < sizeArg)
        return PopulateBuffer(sizeArg);
    return true;
}

UByte GFxStream::ReadU8()
{
    EnsureBufferSize1();
    return pBuffer[Pos++];
}

UInt16 GFxStream::ReadU16()
{
    EnsureBufferSize(sizeof(UInt16));
    UInt16 valVar = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos + 1] << 8));
    Pos += sizeof(UInt16);
    return valVar;
}

UInt32 GFxStream::ReadU32()
{
    EnsureBufferSize(sizeof(UInt32));
    UInt32 valVar = (UInt32(pBuffer[Pos])) | (UInt32(pBuffer[Pos + 1]) << 8) | (UInt32(pBuffer[Pos + 2]) << 16) |
                    (UInt32(pBuffer[Pos + 3]) << 24);
    Pos += sizeof(UInt32);
    return valVar;
}

bool GFxStream::ReadU32(UInt32 *destArg)
{
    if (!EnsureBufferSize(sizeof(UInt32)))
        return false;
    UInt32 vVar = ReadU32();
    if (destArg)
        *destArg = vVar;
    return true;
}

Float GFxStream::ReadFloat()
{
    EnsureBufferSize(sizeof(Float));

    GCOMPILER_ASSERT(sizeof(Float) == sizeof(UInt32));

    union {
        UInt32 ival;
        Float fval;
    };
    ival = (UInt32(pBuffer[Pos])) | (UInt32(pBuffer[Pos + 1]) << 8) | (UInt32(pBuffer[Pos + 2]) << 16) |
           (UInt32(pBuffer[Pos + 3]) << 24);
    Pos += sizeof(Float);
    return fval;
}

SInt8 GFxStream::ReadS8()
{
    return (SInt8)ReadU8();
}
SInt16 GFxStream::ReadS16()
{
    return (SInt16)ReadU16();
}
SInt32 GFxStream::ReadS32()
{
    return (SInt32)ReadU32();
}

UInt GFxStream::ReadVariableCount()
{
    UInt countVar = ReadU8();
    if (countVar == 0xFF)
        countVar = ReadU16();
    return countVar;
}

int GFxStream::Tell()
{
    return FilePos - DataSize + Pos;
}

GFile *GFxStream::GetUnderlyingFile()
{
    SyncFileStream();
    return pInput;
}

#endif
