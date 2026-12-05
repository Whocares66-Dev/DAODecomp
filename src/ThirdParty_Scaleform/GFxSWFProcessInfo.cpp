// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoaderImpl.h"
#include "GFxZlibSupport.h"
#include "GFxParseControl.h"
#include "gfx/GFile.h"

// From src/ThirdParty_Scaleform/0x00913D00_FUN_00913D00.cpp
// FUNCTION: 0x00913D00
GFxSWFProcessInfo::GFxSWFProcessInfo() throw() : Stream(0, 0, 0)
{
}

__forceinline void ReadUInt32Inline(GFile *source, UInt32 &v)
{
    v = 0;
    source->Read((UByte *)&v, 4);
}

// Reads an SWF header and initializes the stream.
// FUNCTION: 0x00913F80
bool GFxSWFProcessInfo::Initialize(GFile *pin, GFxLog *plog, GFxZlibSupportBase *pzlib, GFxParseControl *pparseControl,
                                   bool parseMsg)
{
    FileStartPos = pin->Tell();
    volatile UInt32 hdr;
    volatile UInt32 rawlen;
    ReadUInt32Inline(pin, (UInt32 &)hdr);
    ReadUInt32Inline(pin, (UInt32 &)rawlen);
    UInt32 len = rawlen;
    FileEndPos = FileStartPos + len;
    Header.SWFFlags = 0;

    UInt32 header = hdr;
    UInt32 ver = header >> 24;
    bool compressed = (UByte)header == 'C';
    UInt32 magic = header & 0xFFFFFF;
    Header.FileLength = len;
    Header.Version = ver;
    if (magic != 0x535746 && magic != 0x535743 && magic != 0x584647 && magic != 0x584643)
    {
        if (plog)
            plog->LogError("Error: GFxLoader read failed - file does not start with a SWF header\n");
        return false;
    }

    if ((header & 0xFF0000) == 0x580000)
        Header.SWFFlags = GFxMovieInfo::SWF_Stripped;
    if (compressed)
        Header.SWFFlags |= GFxMovieInfo::SWF_Compressed;

    if (!plog || !pparseControl || !pparseControl->IsVerboseParse())
        parseMsg = false;
    if (parseMsg)
        plog->LogMessageByType(GFxLog::Log_Parse, "SWF File version = %d, File length = %d\n", ver, len);

    GPtr<GFile> pstream = pin;
    if (compressed)
    {
        if (!pzlib)
        {
            if (plog)
                plog->LogError("Error: GFxLoader - unable to read compressed SWF data; GFxZlibState is not set.\n");
            return false;
        }
        if (parseMsg)
            plog->LogMessageByType(GFxLog::Log_Parse, "SWF file is compressed.\n");
        pstream = *pzlib->CreateZlibFile(pin);
        FileEndPos = Header.FileLength - 8;
    }

    Stream.Initialize(pstream, plog, pparseControl);
    Stream.ReadRect(&Header.FrameRect);
    Header.FPS = Float(Stream.ReadU16()) / 256.0f;
    Header.FrameCount = Stream.ReadU16();

    if ((Header.SWFFlags & GFxMovieInfo::SWF_Stripped) && (UInt32)Stream.Tell() < FileEndPos)
    {
        if (Stream.OpenTag() == GFxTag_ExporterInfo)
        {
            Header.ExporterInfo.ReadExporterInfoTag(&Stream, GFxTag_ExporterInfo);
            if (((UInt)Header.ExporterInfo.GetExporterInfo()->Version & ~0xFFu) != 0x0200)
            {
                if (plog)
                    plog->LogError("Error: GFxLoader read failed - incompatible GFX file, version 2.x expected\n");
                return false;
            }
            Stream.CloseTag();
        }
        else
        {
            if (plog)
                plog->LogError("Error: GFxLoader read failed - no ExporterInfo tag in GFX file header\n");
            return false;
        }
    }
    return true;
}
