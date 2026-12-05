// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFile.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLoader.h"
#include "gfx/GFxLog.h"
#include <string.h>
#include "gfx/GStd.h"

// FUNCTION: 0x009104C0 std::garray_base<char,std::garray<char> >::reserve

// FUNCTION: 0x00911590 std::garray<char>::resize_impl

// FUNCTION: 0x00915AD0
int GFxStream::GetTagEndPosition()
{

    GASSERT((TagStackEntryCount - 1) < Stream_TagStackSize);
    return ((TagStackEntryCount - 1) < Stream_TagStackSize) ? TagStack[TagStackEntryCount - 1] : 0;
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

// FUNCTION: 0x00915B10 GFxStream::IsVerboseParseAction
bool GFxStream::IsVerboseParseAction() const
{
    return (ParseFlags & GFxParseControl::VerboseParseAction) != 0;
}

// FUNCTION: 0x00915B60
GFxStream::~GFxStream() throw()
{
}

// FUNCTION: 0x00915BA0
void GFxStream::Initialize(GFile *inputArg, GFxLog *logArg, GFxParseControl *parseControlArg)
{
    pInput = inputArg;
    pLog = logArg;
    pParseControl = parseControlArg;
    ParseFlags = parseControlArg ? parseControlArg->GetParseFlags() : 0;
    CurrentByte = 0;
    UnusedBits = 0;

    if (inputArg)
        FileName = inputArg->GetFilePath();
    else
        FileName = "";

    TagStackEntryCount = 0;
    TagStack[0] = 0;
    TagStack[1] = 0;

    Pos = 0;
    DataSize = 0;
    FilePos = inputArg ? inputArg->Tell() : 0;
}

// FUNCTION: 0x00915C40
bool GFxStream::PopulateBuffer(SInt sizeArg)
{
    GUNUSED(sizeArg);

    if (DataSize == 0)
    {

        if (pInput)
            FilePos = pInput->Tell();
    }

    if (Pos < DataSize)
    {
        memmove(pBuffer, pBuffer + Pos, DataSize - Pos);
        DataSize = DataSize - Pos;
        Pos = 0;
    }
    else if (Pos >= DataSize)
    {
        DataSize = 0;
        Pos = 0;
    }
    bool rvVar;
    if (pInput)
    {
        SInt readSizeVar = BufferSize - (SInt)DataSize;
        SInt bytesVar = pInput->Read(pBuffer + DataSize, readSizeVar);

        if (bytesVar < readSizeVar)
        {
            if (bytesVar > 0)
            {
                DataSize += (UInt)bytesVar;
                FilePos += (UInt)bytesVar;
            }

            memset(pBuffer + DataSize, 0, BufferSize - DataSize);
        }
        else
        {
            DataSize += (UInt)bytesVar;
            FilePos += (UInt)bytesVar;
        }
        rvVar = (bytesVar >= sizeArg);
    }
    else
    {

        pBuffer = BuiltinBuffer;
        BufferSize = sizeof(BuiltinBuffer);
        memset(pBuffer, 0, BufferSize);
        Pos = 0;
        DataSize = BufferSize;
        FilePos += DataSize;
        rvVar = false;
    }
    GASSERT(DataSize <= BufferSize);
    return rvVar;
}

// FUNCTION: 0x00915D20
bool GFxStream::PopulateBuffer1()
{
    return PopulateBuffer(1);
}

// FUNCTION: 0x00915D30
void GFxStream::SyncFileStream()
{
    SInt osVar = pInput->Seek(Tell());
    if (osVar != -1)
    {
        Pos = 0;
        FilePos = (UInt)osVar;
        DataSize = 0;
    }
}

// FUNCTION: 0x00915D70
SInt GFxStream::ReadToBuffer(UByte *destBufArg, UInt szArg)
{
    UInt szFromBufVar = 0;
    if (DataSize == 0)
    {

        FilePos = pInput->Tell();
    }

    if (Pos < DataSize)
    {
        szFromBufVar = GTL::gmin(szArg, DataSize - Pos);
        memmove(destBufArg, pBuffer + Pos, szFromBufVar);
        Pos += szFromBufVar;
        szArg -= szFromBufVar;
        destBufArg += szFromBufVar;
    }
    if (Pos >= DataSize)
    {
        DataSize = 0;
        Pos = 0;
    }

    if (szArg)
    {
        SInt bytesVar = pInput->Read(destBufArg, (SInt)szArg);

        FilePos += (UInt)bytesVar;
        szFromBufVar += bytesVar;
        if (bytesVar < (SInt)szArg)
        {

            memset(destBufArg + bytesVar, 0, szArg - bytesVar);
        }
    }
    return szFromBufVar;
}

// FUNCTION: 0x00915E10
void GFxStream::SetPosition(int osArg)
{
    Align();

    if (TagStackEntryCount > 0)
    {
        GASSERT(osArg <= GetTagEndPosition());
    }

    if (DataSize && (osArg >= (int)(FilePos - DataSize) && osArg < (int)FilePos))
    {
        Pos = UInt(osArg - FilePos + DataSize);
    }
    else
    {

        if ((Tell() == osArg) || (pInput->Seek(osArg) >= 0))
        {
            Pos = 0;
            DataSize = 0;
            FilePos = osArg;
        }
    }
}

// FUNCTION: 0x00915E80
void GFxStream::CloseTag()
{
    GASSERT(TagStackEntryCount > 0);
    TagStackEntryCount--;
    SetPosition(TagStack[TagStackEntryCount]);
    UnusedBits = 0;
}

// FUNCTION: 0x00915EA0
GFxStream::GFxStream(GFile *inputArg, GFxLog *logArg, GFxParseControl *parseControlArg) throw()
{
    BufferSize = sizeof(BuiltinBuffer);
    pBuffer = BuiltinBuffer;

    Initialize(inputArg, logArg, parseControlArg);
}

// FUNCTION: 0x00915EF0 GFxStream::`scalar deleting destructor'

// From src/ThirdParty_Scaleform/0x00915D20_FUN_00915D20.cpp
// FUNCTION: 0x00915F10
GFxStream::GFxStream(const UByte *bufferArg, UInt bufSizeArg, GFxLog *logArg, GFxParseControl *parseControlArg) throw()
{
    pBuffer = const_cast<UByte *>(bufferArg);
    if (pBuffer)
        BufferSize = bufSizeArg;
    else
        BufferSize = 0;

    Initialize(NULL, logArg, parseControlArg);

    DataSize = BufferSize;
    FilePos = BufferSize;
}

void GFxStream::ReadPoint(GPointF *ptArg)
{
    GUNUSED(ptArg);
    GFC_DEBUG_ERROR(1, "GFxStream::ReadPoint not implemented");
}

// FUNCTION: 0x00915F70
UInt GFxStream::ReadUInt(UInt bitcountArg)
{
    GASSERT(bitcountArg <= 32);

    UInt32 valueVar = 0;
    int bitsNeededVar = bitcountArg;

    while (bitsNeededVar > 0)
    {
        if (UnusedBits)
        {
            if (bitsNeededVar >= UnusedBits)
            {

                valueVar |= (CurrentByte << (bitsNeededVar - UnusedBits));

                bitsNeededVar -= UnusedBits;
                UnusedBits = 0;
            }
            else
            {
                int ubitsVar = UnusedBits - bitsNeededVar;

                valueVar |= (CurrentByte >> ubitsVar);

                CurrentByte &= ((1 << ubitsVar) - 1);

                UnusedBits = (UByte)ubitsVar;
                bitsNeededVar = 0;
            }
        }
        else
        {
            CurrentByte = ReadU8();
            UnusedBits = 8;
        }
    }

    GASSERT(bitsNeededVar == 0);

    return valueVar;
}

// FUNCTION: 0x00916010
UInt GFxStream::ReadUInt1()
{
    UInt32 valueVar;

    if (UnusedBits == 0)
    {
        CurrentByte = ReadU8();
        UnusedBits = 7;
        valueVar = (CurrentByte >> 7);
        CurrentByte &= ((1 << 7) - 1);
    }
    else
    {
        UnusedBits--;

        valueVar = (CurrentByte >> UnusedBits);
        CurrentByte &= ((1 << UnusedBits) - 1);
    }

    return valueVar;
}

GFxLog *GFxStream::GetLog() const
{
    return pLog;
}

// FUNCTION: 0x00916080
SInt GFxStream::ReadSInt(UInt bitcountArg)
{
    GASSERT(bitcountArg <= 32);

    SInt32 valueVar = (SInt32)ReadUInt(bitcountArg);

    if (valueVar & (1 << (bitcountArg - 1)))
    {
        valueVar |= -1 << bitcountArg;
    }

    return valueVar;
}

bool GFxStream::IsVerboseParseMorphShape() const
{
    return (ParseFlags & GFxParseControl::VerboseParseMorphShape) != 0;
}

#ifndef GFC_NO_FXPLAYER_VERBOSE_PARSE
#define GFX_STREAM_BUFFER_SIZE 512

#endif
// FUNCTION: 0x009160B0
char *GFxStream::ReadStringWithLength()
{
    Align();

    int lenVar = ReadU8();
    if (lenVar <= 0)
    {
        return NULL;
    }
    else
    {
        char *bufferVar = (char *)GALLOC(lenVar + 1);
        int iVar;
        for (iVar = 0; iVar < lenVar; iVar++)
            bufferVar[iVar] = ReadU8();
        bufferVar[iVar] = 0;

        return bufferVar;
    }
}

// FUNCTION: 0x00916130
GFxTagType GFxStream::OpenTag(GFxTagInfo *pTagInfoArg)
{
    Align();
    int tagOffsetVar = Tell();
    int tagHeaderVar = ReadU16();
    int tagTypeVar = tagHeaderVar >> 6;
    int tagLengthVar = tagHeaderVar & 0x3F;

    GASSERT(UnusedBits == 0);
    if (tagLengthVar == 0x3F)
        tagLengthVar = ReadS32();

    pTagInfoArg->TagOffset = tagOffsetVar;
    pTagInfoArg->TagType = (GFxTagType)tagTypeVar;
    pTagInfoArg->TagLength = tagLengthVar;
    pTagInfoArg->TagDataOffset = Tell();

    if (IsVerboseParse())
        LogParse("---------------Tag type = %d, Tag length = %d, offset = %d\n", tagTypeVar, tagLengthVar,
                 tagOffsetVar);

    GASSERT(TagStackEntryCount < Stream_TagStackSize);
    TagStack[TagStackEntryCount] = Tell() + tagLengthVar;
    TagStackEntryCount++;

    return (GFxTagType)tagTypeVar;
}

// FUNCTION: 0x00916220
GFxTagType GFxStream::OpenTag()
{
    Align();
    int tagHeaderVar = ReadU16();
    int tagTypeVar = tagHeaderVar >> 6;
    int tagLengthVar = tagHeaderVar & 0x3F;

    GASSERT(UnusedBits == 0);
    if (tagLengthVar == 0x3F)
        tagLengthVar = ReadS32();

    if (IsVerboseParse())
        LogParse("---------------Tag type = %d, Tag length = %d\n", tagTypeVar, tagLengthVar);

    GASSERT(TagStackEntryCount < Stream_TagStackSize);
    TagStack[TagStackEntryCount] = Tell() + tagLengthVar;
    TagStackEntryCount++;

    return (GFxTagType)tagTypeVar;
}

// FUNCTION: 0x009162E0
void GFxStream::ReadMatrix(GRenderer::Matrix *pmArg)
{
    Align();
    pmArg->SetIdentity();

    int hasScaleVar = ReadUInt1();
    if (hasScaleVar)
    {
        UInt scaleNbitsVar = ReadUInt(5);
        pmArg->M_[0][0] = ReadSInt(scaleNbitsVar) / 65536.0f;
        pmArg->M_[1][1] = ReadSInt(scaleNbitsVar) / 65536.0f;
    }
    int hasRotateVar = ReadUInt1();
    if (hasRotateVar)
    {
        UInt rotateNbitsVar = ReadUInt(5);
        pmArg->M_[1][0] = ReadSInt(rotateNbitsVar) / 65536.0f;
        pmArg->M_[0][1] = ReadSInt(rotateNbitsVar) / 65536.0f;
    }

    int translateNbitsVar = ReadUInt(5);
    if (translateNbitsVar > 0)
    {
        pmArg->M_[0][2] = (Float)ReadSInt(translateNbitsVar);
        pmArg->M_[1][2] = (Float)ReadSInt(translateNbitsVar);
    }
}

// FUNCTION: 0x009163C0
void GFxStream::ReadCxformRgb(GRenderer::Cxform *cxformArg)
{
    Align();
    UInt hasAddVar = ReadUInt1();
    UInt hasMultVar = ReadUInt1();
    UInt nbitsVar = ReadUInt(4);

    if (hasMultVar)
    {

        cxformArg->M_[0][0] = ReadSInt(nbitsVar) / 256.0f;
        cxformArg->M_[1][0] = ReadSInt(nbitsVar) / 256.0f;
        cxformArg->M_[2][0] = ReadSInt(nbitsVar) / 256.0f;
        cxformArg->M_[3][0] = 1.0f;
    }
    else
    {
        for (UInt iVar = 0; iVar < 4; iVar++)
        {
            cxformArg->M_[iVar][0] = 1.0f;
        }
    }
    if (hasAddVar)
    {
        cxformArg->M_[0][1] = (Float)ReadSInt(nbitsVar);
        cxformArg->M_[1][1] = (Float)ReadSInt(nbitsVar);
        cxformArg->M_[2][1] = (Float)ReadSInt(nbitsVar);
        cxformArg->M_[3][1] = 1.0f;
    }
    else
    {
        for (UInt iVar = 0; iVar < 4; iVar++)
        {
            cxformArg->M_[iVar][1] = 0.0f;
        }
    }
}

// FUNCTION: 0x009164B0
void GFxStream::ReadCxformRgba(GRenderer::Cxform *cxformArg)
{
    Align();

    UInt hasAddVar = ReadUInt1();
    UInt hasMultVar = ReadUInt1();
    UInt nbitsVar = ReadUInt(4);

    if (hasMultVar)
    {

        cxformArg->M_[0][0] = ReadSInt(nbitsVar) / 256.0f;
        cxformArg->M_[1][0] = ReadSInt(nbitsVar) / 256.0f;
        cxformArg->M_[2][0] = ReadSInt(nbitsVar) / 256.0f;
        cxformArg->M_[3][0] = ReadSInt(nbitsVar) / 256.0f;
    }
    else
    {
        for (int iVar = 0; iVar < 4; iVar++)
        {
            cxformArg->M_[iVar][0] = 1.0f;
        }
    }
    if (hasAddVar)
    {
        cxformArg->M_[0][1] = (Float)ReadSInt(nbitsVar);
        cxformArg->M_[1][1] = (Float)ReadSInt(nbitsVar);
        cxformArg->M_[2][1] = (Float)ReadSInt(nbitsVar);
        cxformArg->M_[3][1] = (Float)ReadSInt(nbitsVar);
    }
    else
    {
        for (int iVar = 0; iVar < 4; iVar++)
        {
            cxformArg->M_[iVar][1] = 0.0f;
        }
    }
}

// FUNCTION: 0x009165C0
void GFxStream::ReadRect(GRectF *rect)
{
    Align();
    UInt bits = ReadUInt(5);
    rect->Left = (Float)ReadSInt(bits);
    rect->Right = (Float)ReadSInt(bits);
    rect->Top = (Float)ReadSInt(bits);
    rect->Bottom = (Float)ReadSInt(bits);
}

// FUNCTION: 0x00916630
void GFxStream::ReadRgb(GColor *pcArg)
{

    pcArg->SetRed(ReadU8());
    pcArg->SetGreen(ReadU8());
    pcArg->SetBlue(ReadU8());
    pcArg->SetAlpha(0xFF);
}

// FUNCTION: 0x009166C0
void GFxStream::ReadRgba(GColor *pcArg)
{

    ReadRgb(pcArg);
    pcArg->SetAlpha(ReadU8());
}

#ifndef GFC_NO_FXPLAYER_VERBOSE_PARSE
// FUNCTION: 0x00916700
void GFxStream::LogParseClass(GColor colorArg)
{
    char buffVar[GFX_STREAM_BUFFER_SIZE];
    colorArg.Format(buffVar);
    LogParse(buffVar);
}

#endif
// FUNCTION: 0x00916750
void GFxStream::LogParseClass(const GRectF &rcArg)
{
    char buffVar[512];

    gfc_sprintf(buffVar, 512, "xmin = %g, ymin = %g, xmax = %g, ymax = %g\n", TwipsToPixels(rcArg.Left),
                TwipsToPixels(rcArg.Top), TwipsToPixels(rcArg.Right), TwipsToPixels(rcArg.Bottom));

    LogParse(buffVar);
}

#ifndef GFC_NO_FXPLAYER_VERBOSE_PARSE
// FUNCTION: 0x009167F0
void GFxStream::LogParseClass(const GRenderer::Cxform &cxformArg)
{
    char buffVar[GFX_STREAM_BUFFER_SIZE];
    cxformArg.Format(buffVar);
    LogParse(buffVar);
}

// FUNCTION: 0x00916840
void GFxStream::LogParseClass(const GRenderer::Matrix &matrixArg)
{
    char buffVar[GFX_STREAM_BUFFER_SIZE];
    matrixArg.Format(buffVar);
    LogParse(buffVar);
}

// FUNCTION: 0x00916890
void GFxStream::LogTagBytes()
{
    static const int ROW_BYTES = 16;

    char rowBufVar[ROW_BYTES];
    int rowCountVar = 0;

    while (Tell() < GetTagEndPosition())
    {
        UInt cVar = ReadU8();
        LogParse("%02X", cVar);

        if (cVar < 32)
            cVar = '.';
        if (cVar > 127)
            cVar = '.';
        rowBufVar[rowCountVar] = (UByte)cVar;

        rowCountVar++;
        if (rowCountVar >= ROW_BYTES)
        {
            LogParse("    ");
            for (int iVar = 0; iVar < ROW_BYTES; iVar++)
            {
                LogParse("%c", rowBufVar[iVar]);
            }

            LogParse("\n");
            rowCountVar = 0;
        }
        else
        {
            LogParse(" ");
        }
    }

    if (rowCountVar > 0)
    {
        LogParse("\n");
    }
}

#endif
// FUNCTION: 0x009169A0
char *GFxStream::ReadString()
{
    Align();

    GTL::garray<char> bufferVar;
    char cVar;
    while ((cVar = ReadU8()) != 0)
    {
        bufferVar.push_back(cVar);
    }
    bufferVar.push_back(0);

    if (bufferVar.size() == 0)
    {
        return NULL;
    }

    char *retvalVar = (char *)GALLOC(bufferVar.size());
    memcpy(retvalVar, &bufferVar[0], bufferVar.size());

    return retvalVar;
}
