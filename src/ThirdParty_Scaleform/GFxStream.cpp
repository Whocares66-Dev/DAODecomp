// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
// GFx bit stream, tag decoding and parse logging (0x00915AD0..0x009169A0).
#include "gfx/GFile.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLoader.h"
#include "gfx/GStd.h"
#include <string.h>

// FUNCTION: 0x00915AD0
int GFxStream::GetTagEndPosition()
{
    GASSERT((TagStackEntryCount - 1) < Stream_TagStackSize);
    return ((TagStackEntryCount - 1) < Stream_TagStackSize) ? TagStack[TagStackEntryCount - 1] : 0;
}

GFxLog *GFxStream::GetLog() const
{
    return pLog;
}

// FUNCTION: 0x00915AF0
bool GFxStream::IsVerboseParse() const
{
    return (ParseFlags & GFxParseControl::VerboseParse) != 0;
}

// FUNCTION: 0x00915B00
bool GFxStream::IsVerboseParseShape() const
{
    return (ParseFlags & GFxParseControl::VerboseParseShape) != 0;
}

bool GFxStream::IsVerboseParseMorphShape() const
{
    return (ParseFlags & GFxParseControl::VerboseParseMorphShape) != 0;
}

// FUNCTION: 0x00915B10 GFxStream::IsVerboseParseAction
bool GFxStream::IsVerboseParseAction() const
{
    return (ParseFlags & GFxParseControl::VerboseParseAction) != 0;
}

// FUNCTION: 0x00915B20 TwipsToPixels<float>

// FUNCTION: 0x00915B40 GFxLogBase<GFxStream>::`scalar deleting destructor'

// FUNCTION: 0x00915B60
GFxStream::~GFxStream() throw()
{
}

// FUNCTION: 0x00915BA0
void GFxStream::Initialize(GFile *pinput, GFxLog *plog, GFxParseControl *pparseControl)
{
    pInput = pinput;
    pLog = plog;
    pParseControl = pparseControl;
    ParseFlags = pparseControl ? pparseControl->GetParseFlags() : GFxParseControl::VerboseParseNone;
    CurrentByte = 0;
    UnusedBits = 0;

    if (pinput)
        FileName = pinput->GetFilePath();
    else
        FileName = "";

    TagStackEntryCount = 0;
    TagStack[0] = 0;
    TagStack[1] = 0;

    Pos = 0;
    DataSize = 0;
    FilePos = pinput ? pinput->Tell() : 0;
}

// FUNCTION: 0x00915C40
bool GFxStream::PopulateBuffer(SInt size)
{
    if (!DataSize && pInput)
        FilePos = pInput->Tell();

    if (Pos < DataSize)
    {
        memmove(pBuffer, pBuffer + Pos, DataSize - Pos);
        DataSize -= Pos;
        Pos = 0;
    }
    else
    {
        DataSize = 0;
        Pos = 0;
    }

    bool success;
    if (pInput)
    {
        const SInt readSize = SInt(BufferSize - DataSize);
        const SInt bytes = pInput->Read(pBuffer + DataSize, readSize);

        if (bytes < readSize)
        {
            if (bytes > 0)
            {
                DataSize += bytes;
                FilePos += bytes;
            }

            memset(pBuffer + DataSize, 0, BufferSize - DataSize);
        }
        else
        {
            DataSize += bytes;
            FilePos += bytes;
        }
        success = bytes >= size;
    }
    else
    {
        // A memory stream has no more input. Supply zeroes from the internal buffer.
        pBuffer = BuiltinBuffer;
        BufferSize = sizeof(BuiltinBuffer);
        memset(pBuffer, 0, BufferSize);
        Pos = 0;
        DataSize = BufferSize;
        FilePos += DataSize;
        success = false;
    }
    GASSERT(DataSize <= BufferSize);
    return success;
}

// FUNCTION: 0x00915D20
bool GFxStream::PopulateBuffer1()
{
    return PopulateBuffer(1);
}

// FUNCTION: 0x00915D30
void GFxStream::SyncFileStream()
{
    const SInt position = pInput->Seek(Tell());
    if (position != -1)
    {
        Pos = 0;
        FilePos = position;
        DataSize = 0;
    }
}

// FUNCTION: 0x00915D70
SInt GFxStream::ReadToBuffer(UByte *pdestBuf, UInt sz)
{
    UInt bytesRead = 0;
    if (!DataSize)
        FilePos = pInput->Tell();

    if (Pos < DataSize)
    {
        bytesRead = GTL::gmin(sz, DataSize - Pos);
        memmove(pdestBuf, pBuffer + Pos, bytesRead);
        Pos += bytesRead;
        sz -= bytesRead;
        pdestBuf += bytesRead;
    }
    if (Pos >= DataSize)
    {
        DataSize = 0;
        Pos = 0;
    }

    if (sz)
    {
        const SInt requested = SInt(sz);
        const SInt bytes = pInput->Read(pdestBuf, requested);

        FilePos += bytes;
        bytesRead += bytes;
        if (bytes < requested)
        {
            memset(pdestBuf + bytes, 0, sz - bytes);
        }
    }
    return bytesRead;
}

// FUNCTION: 0x00915E10
void GFxStream::SetPosition(int pos)
{
    Align();

    GASSERT(TagStackEntryCount == 0 || pos <= GetTagEndPosition());

    if (DataSize && pos >= int(FilePos - DataSize) && pos < int(FilePos))
    {
        Pos = pos - FilePos + DataSize;
    }
    else if (Tell() == pos || pInput->Seek(pos) >= 0)
    {
        Pos = 0;
        DataSize = 0;
        FilePos = pos;
    }
}

// FUNCTION: 0x00915E80
void GFxStream::CloseTag()
{
    GASSERT(TagStackEntryCount > 0);
    SetPosition(TagStack[--TagStackEntryCount]);
    UnusedBits = 0;
}

// FUNCTION: 0x00915EA0
GFxStream::GFxStream(GFile *pinput, GFxLog *plog, GFxParseControl *pparseControl) throw()
{
    BufferSize = sizeof(BuiltinBuffer);
    pBuffer = BuiltinBuffer;

    Initialize(pinput, plog, pparseControl);
}

// FUNCTION: 0x00915EF0 GFxStream::`scalar deleting destructor'

// FUNCTION: 0x00915F10
GFxStream::GFxStream(const UByte *pbuffer, UInt bufSize, GFxLog *plog, GFxParseControl *pparseControl) throw()
{
    pBuffer = const_cast<UByte *>(pbuffer);
    if (pBuffer)
        BufferSize = bufSize;
    else
        BufferSize = 0;

    Initialize(NULL, plog, pparseControl);

    DataSize = BufferSize;
    FilePos = BufferSize;
}

// FUNCTION: 0x00915F70
UInt GFxStream::ReadUInt(UInt bitcount)
{
    GASSERT(bitcount <= 32);

    UInt32 value = 0;
    int bitsNeeded = int(bitcount);

    while (bitsNeeded > 0)
    {
        if (UnusedBits)
        {
            if (bitsNeeded >= UnusedBits)
            {
                value |= UInt32(CurrentByte) << (bitsNeeded - UnusedBits);

                bitsNeeded -= UnusedBits;
                UnusedBits = 0;
            }
            else
            {
                const int remaining = UnusedBits - bitsNeeded;

                value |= CurrentByte >> remaining;

                CurrentByte &= (1u << remaining) - 1;

                UnusedBits = UByte(remaining);
                bitsNeeded = 0;
            }
        }
        else
        {
            CurrentByte = ReadU8();
            UnusedBits = 8;
        }
    }

    GASSERT(bitsNeeded == 0);

    return value;
}

// FUNCTION: 0x00916010
UInt GFxStream::ReadUInt1()
{
    UInt32 value;

    if (UnusedBits == 0)
    {
        CurrentByte = ReadU8();
        UnusedBits = 7;
        value = CurrentByte >> 7;
        CurrentByte &= 0x7F;
    }
    else
    {
        --UnusedBits;
        value = CurrentByte >> UnusedBits;
        CurrentByte &= (1u << UnusedBits) - 1;
    }

    return value;
}

// FUNCTION: 0x00916080
SInt GFxStream::ReadSInt(UInt bitcount)
{
    GASSERT(bitcount <= 32);

    UInt32 value = ReadUInt(bitcount);
    if (value & (1u << (bitcount - 1)))
        value |= ~0u << bitcount;

    return SInt(value);
}

// FUNCTION: 0x009160B0
char *GFxStream::ReadStringWithLength()
{
    Align();

    const int length = ReadU8();
    if (length <= 0)
        return NULL;

    char *buffer = static_cast<char *>(GALLOC(length + 1));
    int i;
    for (i = 0; i < length; ++i)
        buffer[i] = ReadU8();
    buffer[i] = 0;
    return buffer;
}

// FUNCTION: 0x00916130
GFxTagType GFxStream::OpenTag(GFxTagInfo *ptagInfo)
{
    Align();
    const int tagOffset = Tell();
    const int tagHeader = ReadU16();
    const GFxTagType tagType = GFxTagType(tagHeader >> 6);
    int tagLength = tagHeader & 0x3F;

    GASSERT(UnusedBits == 0);
    if (tagLength == 0x3F)
        tagLength = ReadS32();

    ptagInfo->TagOffset = tagOffset;
    ptagInfo->TagType = tagType;
    ptagInfo->TagLength = tagLength;
    ptagInfo->TagDataOffset = Tell();

    if (IsVerboseParse())
        LogParse("---------------Tag type = %d, Tag length = %d, offset = %d\n", tagType, tagLength, tagOffset);

    GASSERT(TagStackEntryCount < Stream_TagStackSize);
    TagStack[TagStackEntryCount++] = Tell() + tagLength;

    return tagType;
}

// FUNCTION: 0x00916220
GFxTagType GFxStream::OpenTag()
{
    Align();
    const int tagHeader = ReadU16();
    const GFxTagType tagType = GFxTagType(tagHeader >> 6);
    int tagLength = tagHeader & 0x3F;

    GASSERT(UnusedBits == 0);
    if (tagLength == 0x3F)
        tagLength = ReadS32();

    if (IsVerboseParse())
        LogParse("---------------Tag type = %d, Tag length = %d\n", tagType, tagLength);

    GASSERT(TagStackEntryCount < Stream_TagStackSize);
    TagStack[TagStackEntryCount++] = Tell() + tagLength;

    return tagType;
}

// FUNCTION: 0x009162E0
void GFxStream::ReadMatrix(GRenderer::Matrix *pm)
{
    Align();
    pm->SetIdentity();

    // Scale and rotation use 16.16 fixed point. Translation is in twips.

    if (ReadUInt1())
    {
        const UInt scaleNbits = ReadUInt(5);
        pm->M_[0][0] = ReadSInt(scaleNbits) / 65536.0f;
        pm->M_[1][1] = ReadSInt(scaleNbits) / 65536.0f;
    }
    if (ReadUInt1())
    {
        const UInt rotateNbits = ReadUInt(5);
        pm->M_[1][0] = ReadSInt(rotateNbits) / 65536.0f;
        pm->M_[0][1] = ReadSInt(rotateNbits) / 65536.0f;
    }

    const int translateNbits = ReadUInt(5);
    if (translateNbits > 0)
    {
        pm->M_[0][2] = ReadSInt(translateNbits);
        pm->M_[1][2] = ReadSInt(translateNbits);
    }
}

static inline void ReadRgbOffsets(GFxStream &stream, GRenderer::Cxform &cxform, UInt nbits)
{
    cxform.M_[0][1] = stream.ReadSInt(nbits);
    cxform.M_[1][1] = stream.ReadSInt(nbits);
    cxform.M_[2][1] = stream.ReadSInt(nbits);
}

static inline void ReadRgbMultipliers(GFxStream &stream, GRenderer::Cxform &cxform, UInt nbits)
{
    cxform.M_[0][0] = stream.ReadSInt(nbits) / 256.0f;
    cxform.M_[1][0] = stream.ReadSInt(nbits) / 256.0f;
    cxform.M_[2][0] = stream.ReadSInt(nbits) / 256.0f;
}

// FUNCTION: 0x009163C0
void GFxStream::ReadCxformRgb(GRenderer::Cxform *cxform)
{
    Align();
    const UInt hasAdd = ReadUInt1();
    const UInt hasMult = ReadUInt1();
    const UInt nbits = ReadUInt(4);

    if (hasMult)
    {
        ReadRgbMultipliers(*this, *cxform, nbits);
        cxform->M_[3][0] = 1.0f;
    }
    else
    {
        for (UInt i = 0; i < 4; ++i)
            cxform->M_[i][0] = 1.0f;
    }

    if (hasAdd)
    {
        ReadRgbOffsets(*this, *cxform, nbits);
        cxform->M_[3][1] = 1.0f;
    }
    else
    {
        for (UInt i = 0; i < 4; ++i)
            cxform->M_[i][1] = 0.0f;
    }
}

// FUNCTION: 0x009164B0
void GFxStream::ReadCxformRgba(GRenderer::Cxform *cxform)
{
    Align();

    const UInt hasAdd = ReadUInt1();
    const UInt hasMult = ReadUInt1();
    const UInt nbits = ReadUInt(4);

    if (hasMult)
    {
        ReadRgbMultipliers(*this, *cxform, nbits);
        cxform->M_[3][0] = ReadSInt(nbits) / 256.0f;
    }
    else
    {
        for (UInt i = 0; i < 4; ++i)
            cxform->M_[i][0] = 1.0f;
    }

    if (hasAdd)
    {
        ReadRgbOffsets(*this, *cxform, nbits);
        cxform->M_[3][1] = ReadSInt(nbits);
    }
    else
    {
        for (UInt i = 0; i < 4; ++i)
            cxform->M_[i][1] = 0.0f;
    }
}

// FUNCTION: 0x009165C0
void GFxStream::ReadRect(GRectF *rect)
{
    Align();
    const UInt bits = ReadUInt(5);
    rect->Left = ReadSInt(bits);
    rect->Right = ReadSInt(bits);
    rect->Top = ReadSInt(bits);
    rect->Bottom = ReadSInt(bits);
}

void GFxStream::ReadPoint(GPointF *ppt)
{
    GUNUSED(ppt);
    GFC_DEBUG_ERROR(1, "GFxStream::ReadPoint not implemented");
}

// FUNCTION: 0x00916630
void GFxStream::ReadRgb(GColor *pc)
{
    pc->SetRed(ReadU8());
    pc->SetGreen(ReadU8());
    pc->SetBlue(ReadU8());
    pc->SetAlpha(0xFF);
}

// FUNCTION: 0x009166C0
void GFxStream::ReadRgba(GColor *pc)
{
    ReadRgb(pc);
    pc->SetAlpha(ReadU8());
}

#ifndef GFC_NO_FXPLAYER_VERBOSE_PARSE
// FUNCTION: 0x00916700
void GFxStream::LogParseClass(GColor color)
{
    char buffer[Stream_BufferSize];
    color.Format(buffer);
    LogParse(buffer);
}

// FUNCTION: 0x00916750
void GFxStream::LogParseClass(const GRectF &rect)
{
    char buffer[Stream_BufferSize];

    gfc_sprintf(buffer, sizeof(buffer), "xmin = %g, ymin = %g, xmax = %g, ymax = %g\n", TwipsToPixels(rect.Left),
                TwipsToPixels(rect.Top), TwipsToPixels(rect.Right), TwipsToPixels(rect.Bottom));

    LogParse(buffer);
}

// FUNCTION: 0x009167F0
void GFxStream::LogParseClass(const GRenderer::Cxform &cxform)
{
    char buffer[Stream_BufferSize];
    cxform.Format(buffer);
    LogParse(buffer);
}

// FUNCTION: 0x00916840
void GFxStream::LogParseClass(const GRenderer::Matrix &matrix)
{
    char buffer[Stream_BufferSize];
    matrix.Format(buffer);
    LogParse(buffer);
}

// FUNCTION: 0x00916890
void GFxStream::LogTagBytes()
{
    const int rowBytes = 16;

    char row[rowBytes];
    int count = 0;

    while (Tell() < GetTagEndPosition())
    {
        UInt c = ReadU8();
        LogParse("%02X", c);

        if (c < 32 || c > 127)
            c = '.';
        row[count++] = char(c);

        if (count >= rowBytes)
        {
            LogParse("    ");
            for (int i = 0; i < rowBytes; ++i)
                LogParse("%c", row[i]);
            LogParse("\n");
            count = 0;
        }
        else
        {
            LogParse(" ");
        }
    }

    if (count > 0)
        LogParse("\n");
}

#endif

// FUNCTION: 0x009169A0
char *GFxStream::ReadString()
{
    Align();

    GTL::garray<char> buffer;
    char c;
    while ((c = ReadU8()) != 0)
        buffer.push_back(c);
    buffer.push_back(0);

    if (!buffer.size())
        return NULL;

    char *result = static_cast<char *>(GALLOC(buffer.size()));
    memcpy(result, &buffer[0], buffer.size());

    return result;
}
