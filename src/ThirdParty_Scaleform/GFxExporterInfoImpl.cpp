// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFile.h"

// FUNCTION: 0x00913E50
void GFxExporterInfoImpl::ReadExporterInfoTag(GFxStream* stream, GFxTagType tagType)
{
    UInt flags = 0;
    UInt16 version = stream->ReadU16();
    if (version >= 0x10a)
        flags = stream->ReadU32();

    UInt16 format = stream->ReadU16();
    char* prefix = stream->ReadStringWithLength();
    char* name = stream->ReadStringWithLength();
    stream->LogParse("  ExportInfo: tagType = %d, tool ver = %d.%d, imgfmt = %d, prefix = '%s', swfname = '%s', flags = 0x%X\n",
                     tagType, version >> 8, version & 255, format, prefix, name, flags);
    SetData(version, static_cast<GFxLoader::FileFormatType>(format), name, prefix, flags);
    GMemory::Free(prefix);
    GMemory::Free(name);
}
