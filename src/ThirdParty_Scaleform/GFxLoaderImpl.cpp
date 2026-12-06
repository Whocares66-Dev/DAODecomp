// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxImageResource.h"
#include "GFxLoader.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxLoadProcess.h"
#include "GFxMovieImageLoadTask.h"
#include <string.h>
#include "gfx/GFile.h"
#include "gfx/GImage.h"
#include "gfx/GImageInfo.h"
#include "gfx/GFunctions.h"
#include <windows.h>
#include "GFxZlibSupport.h"
#include "GFxParseControl.h"

// === FROM GFxLoaderImpl.cpp ===

// GFxLoaderImpl's destructor on the SDK's class (gfx/GFxLoaderImpl.h). The
// game's destructor body is a separate function, 0x009135F0 (it abandons the
// pending load tasks: it gets the task manager, state 0x16, and walks the load
// process list under the lock). The SDK header has no such member, so it is
// called as the unnamed function it is and is not decompiled yet.

extern "C" int GFx_Compile_with_GFC_BUILD_DEBUG = 0;

// FUNCTION: 0x00913D70 GFxImageResource::GFxImageResource
// FUNCTION: 0x00913DD0 GFxImageResource::GetKey
// FUNCTION: 0x00913E00 GFxImageResource::GetResourceTypeCode

// CJK/punctuation kinsoku line-break table (GOG .data 0x00C17360..0x00C17580, 136 entries = 544 B).
GFxWWHelper::CharBreakInfo GFxWWHelper::CharBreakInfoArray[] = {
    {0x0021, GFxWWHelper::CBI_NonStartingChar},
    {0x0022, GFxWWHelper::CBI_NonStartingChar | GFxWWHelper::CBI_NonTerminatingChar},
    {0x0024, GFxWWHelper::CBI_NonTerminatingChar},
    {0x0025, GFxWWHelper::CBI_NonStartingChar},
    {0x0027, GFxWWHelper::CBI_NonStartingChar | GFxWWHelper::CBI_NonTerminatingChar},
    {0x0028, GFxWWHelper::CBI_NonTerminatingChar},
    {0x0029, GFxWWHelper::CBI_NonStartingChar},
    {0x00B1, GFxWWHelper::CBI_NonTerminatingChar},
    {0x002E, GFxWWHelper::CBI_NonStartingChar | GFxWWHelper::CBI_NonTerminatingChar},
    {0x002F, GFxWWHelper::CBI_NonStartingChar | GFxWWHelper::CBI_NonTerminatingChar},
    {0x003A, GFxWWHelper::CBI_NonStartingChar},
    {0x003B, GFxWWHelper::CBI_NonStartingChar},
    {0x003F, GFxWWHelper::CBI_NonStartingChar},
    {0x005B, GFxWWHelper::CBI_NonTerminatingChar},
    {0x005C, GFxWWHelper::CBI_NonTerminatingChar},
    {0x005D, GFxWWHelper::CBI_NonStartingChar},
    {0x007B, GFxWWHelper::CBI_NonTerminatingChar},
    {0x007D, GFxWWHelper::CBI_NonStartingChar},
    {0x00A2, GFxWWHelper::CBI_NonStartingChar},
    {0x00A3, GFxWWHelper::CBI_NonTerminatingChar},
    {0x00A5, GFxWWHelper::CBI_NonTerminatingChar},
    {0x00A7, GFxWWHelper::CBI_NonTerminatingChar},
    {0x00B0, GFxWWHelper::CBI_NonStartingChar},
    {0x00B1, GFxWWHelper::CBI_NonTerminatingChar},
    {0x00B7, GFxWWHelper::CBI_NonStartingChar},
    {0x058A, GFxWWHelper::CBI_NonStartingChar},
    {0x2010, GFxWWHelper::CBI_NonStartingChar},
    {0x2012, GFxWWHelper::CBI_NonStartingChar},
    {0x2013, GFxWWHelper::CBI_NonStartingChar},
    {0x2014, GFxWWHelper::CBI_NonStartingChar},
    {0x2018, GFxWWHelper::CBI_NonTerminatingChar},
    {0x2019, GFxWWHelper::CBI_NonStartingChar},
    {0x201C, GFxWWHelper::CBI_NonTerminatingChar},
    {0x201D, GFxWWHelper::CBI_NonStartingChar},
    {0x2024, GFxWWHelper::CBI_NonStartingChar},
    {0x2025, GFxWWHelper::CBI_NonStartingChar},
    {0x2026, GFxWWHelper::CBI_NonStartingChar},
    {0x2027, GFxWWHelper::CBI_NonStartingChar},
    {0x2032, GFxWWHelper::CBI_NonStartingChar},
    {0x2033, GFxWWHelper::CBI_NonStartingChar},
    {0x2035, GFxWWHelper::CBI_NonTerminatingChar},
    {0x20A7, GFxWWHelper::CBI_NonTerminatingChar},
    {0x2103, GFxWWHelper::CBI_NonStartingChar},
    {0x2109, GFxWWHelper::CBI_NonStartingChar},
    {0x2116, GFxWWHelper::CBI_NonTerminatingChar},
    {0x2212, GFxWWHelper::CBI_NonTerminatingChar},
    {0x2213, GFxWWHelper::CBI_NonTerminatingChar},
    {0x2122, GFxWWHelper::CBI_NonStartingChar},
    {0x2574, GFxWWHelper::CBI_NonStartingChar},
    {0x266F, GFxWWHelper::CBI_NonTerminatingChar},
    {0x3001, GFxWWHelper::CBI_NonStartingChar},
    {0x3002, GFxWWHelper::CBI_NonStartingChar},
    {0x3005, GFxWWHelper::CBI_NonStartingChar},
    {0x3008, GFxWWHelper::CBI_NonTerminatingChar},
    {0x3009, GFxWWHelper::CBI_NonStartingChar},
    {0x300A, GFxWWHelper::CBI_NonTerminatingChar},
    {0x300B, GFxWWHelper::CBI_NonStartingChar},
    {0x300C, GFxWWHelper::CBI_NonTerminatingChar},
    {0x300D, GFxWWHelper::CBI_NonStartingChar},
    {0x300E, GFxWWHelper::CBI_NonTerminatingChar},
    {0x300F, GFxWWHelper::CBI_NonStartingChar},
    {0x3010, GFxWWHelper::CBI_NonTerminatingChar},
    {0x3011, GFxWWHelper::CBI_NonStartingChar},
    {0x3012, GFxWWHelper::CBI_NonTerminatingChar},
    {0x3014, GFxWWHelper::CBI_NonTerminatingChar},
    {0x3015, GFxWWHelper::CBI_NonStartingChar},
    {0x301C, GFxWWHelper::CBI_NonStartingChar},
    {0x301D, GFxWWHelper::CBI_NonTerminatingChar},
    {0x301E, GFxWWHelper::CBI_NonStartingChar},
    {0x301F, GFxWWHelper::CBI_NonStartingChar},
    {0x3041, GFxWWHelper::CBI_NonStartingChar},
    {0x3043, GFxWWHelper::CBI_NonStartingChar},
    {0x3045, GFxWWHelper::CBI_NonStartingChar},
    {0x3047, GFxWWHelper::CBI_NonStartingChar},
    {0x3049, GFxWWHelper::CBI_NonStartingChar},
    {0x3063, GFxWWHelper::CBI_NonStartingChar},
    {0x3083, GFxWWHelper::CBI_NonStartingChar},
    {0x3085, GFxWWHelper::CBI_NonStartingChar},
    {0x3087, GFxWWHelper::CBI_NonStartingChar},
    {0x308E, GFxWWHelper::CBI_NonStartingChar},
    {0x309B, GFxWWHelper::CBI_NonStartingChar},
    {0x309C, GFxWWHelper::CBI_NonStartingChar},
    {0x309D, GFxWWHelper::CBI_NonStartingChar},
    {0x309E, GFxWWHelper::CBI_NonStartingChar},
    {0x30A1, GFxWWHelper::CBI_NonStartingChar},
    {0x30A3, GFxWWHelper::CBI_NonStartingChar},
    {0x30A5, GFxWWHelper::CBI_NonStartingChar},
    {0x30A7, GFxWWHelper::CBI_NonStartingChar},
    {0x30A9, GFxWWHelper::CBI_NonStartingChar},
    {0x30C3, GFxWWHelper::CBI_NonStartingChar},
    {0x30E3, GFxWWHelper::CBI_NonStartingChar},
    {0x30E5, GFxWWHelper::CBI_NonStartingChar},
    {0x30E7, GFxWWHelper::CBI_NonStartingChar},
    {0x30EE, GFxWWHelper::CBI_NonStartingChar},
    {0x30F5, GFxWWHelper::CBI_NonStartingChar},
    {0x30F6, GFxWWHelper::CBI_NonStartingChar},
    {0x30FB, GFxWWHelper::CBI_NonStartingChar},
    {0x30FC, GFxWWHelper::CBI_NonStartingChar},
    {0x30FD, GFxWWHelper::CBI_NonStartingChar},
    {0x30FE, GFxWWHelper::CBI_NonStartingChar},
    {0xFDFC, GFxWWHelper::CBI_NonStartingChar},
    {0xFE50, GFxWWHelper::CBI_NonStartingChar},
    {0xFE51, GFxWWHelper::CBI_NonStartingChar},
    {0xFE52, GFxWWHelper::CBI_NonStartingChar},
    {0xFE54, GFxWWHelper::CBI_NonStartingChar},
    {0xFE55, GFxWWHelper::CBI_NonStartingChar},
    {0xFE56, GFxWWHelper::CBI_NonStartingChar},
    {0xFE57, GFxWWHelper::CBI_NonStartingChar},
    {0xFE59, GFxWWHelper::CBI_NonTerminatingChar},
    {0xFE5A, GFxWWHelper::CBI_NonStartingChar},
    {0xFE5B, GFxWWHelper::CBI_NonTerminatingChar},
    {0xFE5C, GFxWWHelper::CBI_NonStartingChar},
    {0xFE5D, GFxWWHelper::CBI_NonTerminatingChar},
    {0xFE5E, GFxWWHelper::CBI_NonStartingChar},
    {0xFE6A, GFxWWHelper::CBI_NonStartingChar},
    {0xFF01, GFxWWHelper::CBI_NonStartingChar},
    {0xFF04, GFxWWHelper::CBI_NonTerminatingChar},
    {0xFF05, GFxWWHelper::CBI_NonStartingChar},
    {0xFF08, GFxWWHelper::CBI_NonTerminatingChar},
    {0xFF09, GFxWWHelper::CBI_NonStartingChar},
    {0xFF0C, GFxWWHelper::CBI_NonStartingChar},
    {0xFF0E, GFxWWHelper::CBI_NonStartingChar},
    {0xFF1A, GFxWWHelper::CBI_NonStartingChar},
    {0xFF1B, GFxWWHelper::CBI_NonStartingChar},
    {0xFF1F, GFxWWHelper::CBI_NonStartingChar},
    {0xFF20, GFxWWHelper::CBI_NonTerminatingChar},
    {0xFF3B, GFxWWHelper::CBI_NonTerminatingChar},
    {0xFF3D, GFxWWHelper::CBI_NonStartingChar},
    {0xFF5B, GFxWWHelper::CBI_NonTerminatingChar},
    {0xFF5D, GFxWWHelper::CBI_NonStartingChar},
    {0xFF61, GFxWWHelper::CBI_NonStartingChar},
    {0xFF64, GFxWWHelper::CBI_NonStartingChar},
    {0xFFE0, GFxWWHelper::CBI_NonStartingChar | GFxWWHelper::CBI_NonTerminatingChar},
    {0xFFE1, GFxWWHelper::CBI_NonTerminatingChar},
    {0xFFE5, GFxWWHelper::CBI_NonTerminatingChar},
    {0xFFE6, GFxWWHelper::CBI_NonTerminatingChar},
};

template <>
inline __declspec(noinline) void GTL::ghash_set<GFxSharedStateImpl::StatePtr,
                                                GFxSharedStateImpl::StatePtrHashOp>::check_expand()
{
    if (pTable == NULL)
    {
        set_raw_capacity(GFC_HASH_MIN_SIZE);
    }
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
    {
        set_raw_capacity((pTable->SizeMask + 1) * 2);
    }
}

// FUNCTION: 0x009131C0 GFxResourceLib::BindHandle::~BindHandle

// The variadic inline is emitted out of line here (GFxSWFProcessInfo::Initialize logs the SWF header through it).
// FUNCTION: 0x009131F0 GFxLog::LogMessageByType
void (GFxLog::*EmitLogMessageByType())(GFxLog::LogMessageType, const char *, ...)
{
    return &GFxLog::LogMessageByType;
}

// FUNCTION: 0x00913210
void GFxExporterInfoImpl::SetData(UInt16 version, GFxLoader::FileFormatType format, const char *name,
                                  const char *prefix, UInt flags)
{
    SI.Version = version;
    SI.Format = format;
    Prefix = prefix ? prefix : "";
    SWFName = name ? name : "";
    SI.pSWFName = SWFName.ToCStr();
    SI.pPrefix = Prefix.ToCStr();
    SI.ExportFlags = flags;
}

static __forceinline GFxMovieDefImpl *ResolveMovieBinding(GFxMovieBindProcess *process, GFxMovieDefImpl *movie,
                                                          GFxLoadStates *states, UInt flags,
                                                          GFxLoaderImpl::LoadStackItem *stack)
{
    if (process && ((flags & GFxLoader::LoadWaitCompletion) || !states->SubmitBackgroundTask(process)))
        process->Execute();

    GFxLoaderImpl::LoadStackItem *entry = stack;
    while (entry)
    {
        if (entry->pDefImpl == movie)
            goto recursiveImport;
        entry = entry->pNext;
    }

    if (flags & GFxLoader::LoadWaitCompletion)
    {
        if (movie->pBindData->WaitForBindStateFlags(GFxMovieDefImpl::BSF_LastFrameLoaded))
            goto success;
        goto failure;
    }
    goto waitForFirstFrame;

recursiveImport:
    if (!entry->pNext)
        goto success;
    if (states->pLog)
    {
        GFxString trace;
        char line[128] = {0};
        do
        {
            gfc_sprintf(line, sizeof(line), "%s\n", stack->pDefImpl->GetFileURL());
            trace += line;
            stack = stack->pNext;
        } while (stack);
        gfc_sprintf(line, sizeof(line), "%s\n", movie->GetFileURL());
        trace += line;
        states->pLog->LogError("Error: Recursive import detected. Import stack:\n%s", trace.ToCStr());
    }
    goto failure;

waitForFirstFrame:
    if (!(flags & GFxLoader::LoadWaitFrame1))
        goto success;
    if (!movie->pBindData->WaitForBindStateFlags(GFxMovieDefImpl::BSF_Frame1Loaded))
        goto failure;
success:
    return movie;
failure:
    movie->Release();
    return 0;
}

// FUNCTION: 0x00913280
GFxLoaderImpl::FileFormatType GFxLoaderImpl::DetectFileFormat(GFile *file)
{
    if (file == 0)
        return GFxLoader::File_Unopened;

    int pos = file->Tell();
    FileFormatType format = GFxLoader::File_Unknown;
    unsigned char buf[4];
    buf[0] = 0;
    buf[1] = 0;
    buf[2] = 0;
    buf[3] = 0;
    int bytesRead = file->Read(buf, 4);
    if (bytesRead <= 0)
        return GFxLoader::File_Unknown;

    switch (buf[0])
    {
    case 'C':
    case 'F':
        if (buf[1] == 'W')
        {
            if (buf[2] == 'S')
                format = GFxLoader::File_SWF;
        }
        else if (buf[1] == 'F' && buf[2] == 'X')
        {
            format = GFxLoader::File_GFX;
        }
        break;
    case 0xFF:
        if (buf[1] == 0xD8)
            format = GFxLoader::File_JPEG;
        break;
    case 0x89:
        if (buf[1] == 'P' && buf[2] == 'N' && buf[3] == 'G')
            format = GFxLoader::File_PNG;
        break;
    case 'G':
        if (buf[1] == 'I')
        {
            if (buf[2] == 'F' && buf[3] == '8')
                format = GFxLoader::File_GIF;
        }
        else if (buf[1] == 'F' && buf[2] == 'X')
        {
            format = GFxLoader::File_GFX;
        }
        break;
    case 'D':
        if (buf[1] == 'D' && buf[2] == 'S')
            format = GFxLoader::File_DDS;
        break;
    }

    file->Seek(pos, GFile::Seek_Set);

    if (format == GFxLoader::File_Unknown)
    {
        const char *path = file->GetFilePath();
        if (path != 0)
        {
            const char *ext = strrchr(path, '.');
            if (GFxString::CompareNoCase(ext, ".tga") == 0)
                format = GFxLoader::File_TGA;
        }
    }

    return format;
}

// FUNCTION: 0x009134C0 GFxLogBase<GFxSharedStateImpl>::`scalar deleting destructor'

// FUNCTION: 0x009134E0 GFxLogBase<GFxLoaderImpl>::`scalar deleting destructor'

// From src/ThirdParty_Scaleform/0x00913500_FUN_00913500.cpp
// FUNCTION: 0x00913500 GFxURLBuilder::LocationInfo::~LocationInfo

// Inserts an allocated node into the object's linked list under its lock.
// From src/ThirdParty_Scaleform/0x00913540_FUN_00913540.cpp
// FUNCTION: 0x00913540
void GFxLoaderImpl::RegisterLoadProcess(GFxLoaderTask *ptask)
{
    GLock::Locker lock(&LoadProcessesLock);
    GFxLoadProcessNode *pnode = new GFxLoadProcessNode(ptask);
    LoadProcesses.PushBack(pnode);
}

// FUNCTION: 0x00913590
void GFxLoaderImpl::UnRegisterLoadProcess(GFxLoaderTask *task)
{
    GLock::Locker lock(&LoadProcessesLock);
    for (GFxLoadProcessNode *node = LoadProcesses.GetFirst(); !LoadProcesses.IsNull(node);
         node = GPodDList<GFxLoadProcessNode>::GetNext(node))
    {
        if (node->pTask == task)
        {
            LoadProcesses.Remove(node);
            delete node;
            break;
        }
    }
}

// From src/ThirdParty_Scaleform/0x009135F0_FUN_009135F0.cpp
// FUNCTION: 0x009135F0
void GFxLoaderImpl::CancelLoading()
{
    GPtr<GFxTaskManager> ptm = pSharedState->GetTaskManager();
    if (!ptm)
        return;

    GLock::Locker guard(&LoadProcessesLock);
    GFxLoadProcessNode *pnode = LoadProcesses.GetFirst();
    while (!LoadProcesses.IsNull(pnode))
    {
        LoadProcesses.Remove(pnode);
        ptm->AbandonTask(pnode->pTask);
        delete pnode;
        pnode = LoadProcesses.GetFirst();
    }
}

// FUNCTION: 0x00913670
GFxMovieDefImpl *GFxLoaderImpl::BindMovieAndWait(GFxMovieDefImpl *movie, GFxMovieBindProcess *process,
                                                 GFxLoadStates *states, UInt flags, LoadStackItem *stack)
{
    return ResolveMovieBinding(process, movie, states, flags, stack);
}

// FUNCTION: 0x00913810
GFxMovieDefImpl *GFxLoaderImpl::CreateMovieDefImpl(GFxLoadStates *pls, GFxMovieDataDef *pmd, UInt loadConstants,
                                                   GFxMovieBindProcess **ppbindProcess, bool checkCreate,
                                                   LoadStackItem *ploadStack)
{
    GUNUSED(checkCreate);
    GFxMovieDefBindStates *pbindStates = pls->GetBindStates();
    GFxResourceLib::BindHandle bh;
    GFxResourceKey key = GFxMovieDefImpl::CreateMovieKey(pmd, pbindStates);
    GFxMovieDefImpl *pm = 0;

    if (pls->GetLib()->BindResourceKey(&bh, key) == GFxResourceLib::RS_NeedsResolve)
    {
        pm = new GFxMovieDefImpl(pmd, pbindStates, pls->pLoaderImpl, loadConstants, pls->pLoaderImpl->pSharedState, 0);
        if (ppbindProcess)
        {
            *ppbindProcess = new GFxMovieBindProcess(pls, pm, ploadStack);
            if (!*ppbindProcess)
            {
                if (pm)
                    pm->Release();
                pm = 0;
            }
        }
        if (pm)
        {
            bh.ResolveResource(pm);
        }
        else
        {
            GFxString errorMessage = GFxString("Failed to bind SWF file \"") + pmd->GetFileURL() + "\"\n";
            bh.CancelResolve(errorMessage.ToCStr());
            return 0;
        }
    }
    else
    {
        pm = (GFxMovieDefImpl *)bh.WaitForResolve();
        if (!pm)
        {
            if (pls->GetLog())
                pls->GetLog()->LogError("Error: %s", bh.GetResolveError());
            return 0;
        }
    }

    return pm;
}

// FUNCTION: 0x00913A60
GFxMovieDefImpl *GFxLoaderImpl::CreateMovie_LoadState(GFxLoadStates *states, GFxMovieDataDef *data, UInt flags)
{
    if (data)
        states->SetRelativePathForDataDef(data);

    GPtr<GFxMovieBindProcess> process;
    GFxMovieDefImpl *movie = CreateMovieDefImpl(states, data, flags, &process.GetRawRef(), false, 0);
    if (!movie)
        return 0;
    return BindMovieAndWait(movie, process, states, flags);
}

// FUNCTION: 0x00913AE0
GImageInfoBase *GFxLoaderImpl::CreateStaticUserImage()
{
    GImage *image = new GImage(GImageBase::Image_ARGB_8888, 57, 36);
    if (image)
    {
        static char pattern[] = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaarr#"
                                "rrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrr##rg##gg##g#ggg###g##ggg#gg#g#g#g#gg#"
                                "ggggbb#bb#b#b#b#bb#b##bbb#bb#b#b#bb###b##by###y#y#y#yyyy#"
                                "yyyyyyyyyyyyyyy###yyyyycccccccccccccccccccccccccccccccccccccc";
        for (int tileY = 0; tileY < 12; ++tileY)
        {
            int tileX = 0;
            do
            {
                UInt color = 0;
                switch (pattern[tileY * 19 + tileX])
                {
                case '#':
                    color = 0xff000000;
                    break;
                case 'r':
                    color = 0x80ff2020;
                    break;
                case 'g':
                    color = 0x8020ff20;
                    break;
                case 'b':
                    color = 0x802020ff;
                    break;
                case 'y':
                    color = 0x80ffff00;
                    break;
                case 'a':
                    color = 0x80ff00ff;
                    break;
                case 'c':
                    color = 0x8000ffff;
                    break;
                }
                for (int y = 0; y < 3; ++y)
                    for (int x = 0; x < 3; ++x)
                        image->SetPixelRGBA(3 * tileX + x, 3 * tileY + y, color);
                ++tileX;
            } while (tileX < 19);
        }
    }
    GImageInfo *info = new GImageInfo(image, false);
    if (image)
        image->Release();
    return info;
}

// FUNCTION: 0x00913CB0 GFxLogBase<GFxLog>::LogScriptWarning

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

// FUNCTION: 0x00913E50
void GFxExporterInfoImpl::ReadExporterInfoTag(GFxStream *stream, GFxTagType tagType)
{
    UInt flags = 0;
    UInt16 version = stream->ReadU16();
    if (version >= 0x10a)
        flags = stream->ReadU32();

    UInt16 format = stream->ReadU16();
    char *prefix = stream->ReadStringWithLength();
    char *name = stream->ReadStringWithLength();
    stream->LogParse("  ExportInfo: tagType = %d, tool ver = %d.%d, imgfmt = %d, "
                     "prefix = '%s', swfname = '%s', flags = 0x%X\n",
                     tagType, version >> 8, version & 255, format, prefix, name, flags);
    SetData(version, static_cast<GFxLoader::FileFormatType>(format), name, prefix, flags);
    GMemory::Free(prefix);
    GMemory::Free(name);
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

// FUNCTION: 0x009142A0
GFxLoaderTask::GFxLoaderTask(GFxLoadStates *pls, TaskId id) : GFxTask(id), pLoadStates(pls)
{
    pLoadStates->pLoaderImpl->RegisterLoadProcess(this);
}

// FUNCTION: 0x00914300
GFxLoaderTask::~GFxLoaderTask()
{
    pLoadStates->pLoaderImpl->UnRegisterLoadProcess(this);
}

// FUNCTION: 0x00914340
GFxLoaderImpl::~GFxLoaderImpl()
{
    CancelLoading();
}

// === FROM GFxMovieImageLoadTask.cpp ===

static __forceinline GImage *OpenImage(GFile *file, const GFxLoader::FileFormatType &type, GFxLog *log,
                                       GRefCountBaseImpl *jpeg, GRefCountBaseImpl *png)
{
    return GFxImageCreator::LoadBuiltinImage(file, type, 1, log, reinterpret_cast<GFxJpegSupport *>(jpeg),
                                             reinterpret_cast<GFxPNGSupport *>(png));
}

// FUNCTION: 0x009143A0 [thunk]:GFxLoaderImpl::`vector deleting destructor'

// FUNCTION: 0x009143B0 [thunk]:GFxLoaderImpl::`vector deleting destructor'

// FUNCTION: 0x009143C0 GFxLoaderImpl::GetSharedImpl

// === FROM GFxLoaderTask.cpp ===

// FUNCTION: 0x009143D0
GFxMovieImageLoadTask::GFxMovieImageLoadTask(GFxMovieDataDef *movieData, GFxMovieDefImpl *movieDef, GFile *source,
                                             GFxLoader::FileFormatType format, GFxLoadStates *states)
    : GFxLoaderTask(states, Id_MovieImageLoad), data(movieData), movie(movieDef), file(source), fileType(format)
{
}

// FUNCTION: 0x00914440
void GFxMovieImageLoadTask::Execute()
{
    GImageInfoBase *image = 0;
    GImage *decoded = OpenImage(file, fileType, pLoadStates->pLog, pLoadStates->pJpegSupport, pLoadStates->pPngSupport);
    if (decoded)
    {
        GUI::ImageCreateInfo info;
        GFxRenderConfig *config = pLoadStates->GetRenderConfig();
        info.type = GFxImageCreateInfo::Input_Image;
        info.image = decoded;
        info.fileInfo = 0;
        info.mode = GFxResource::Use_None;
        info.opener = 0;
        info.log = 0;
        info.jpeg = 0;
        info.png = 0;
        info.render = reinterpret_cast<RenderInfo *>(config);
        info.flag = false;
        info.flag = pLoadStates->IsThreadedLoading();
        image = static_cast<GImageInfoBase *>(pLoadStates->pBindStates->pImageCreator->CreateImage(info));
        if (image)
            imageResource = *new GFxImageResource(image, GFxResource::Use_Bitmap);
    }
    GFxImageResource *resource = static_cast<GFxImageResource *>(imageResource.GetPtr());
    if (resource)
    {
        data->InitImageFileMovieDef(file->GetLength(), resource);
        movie->pBindData->UpdateBindingFrame(data->GetLoadingFrame(), data->GetFileBytes());
        movie->pBindData->SetBindState(GFxMovieDefImpl::BS_Finished | GFxMovieDefImpl::BSF_Frame1Loaded |
                                       GFxMovieDefImpl::BSF_LastFrameLoaded);
    }
    else
        movie->pBindData->SetBindState(GFxMovieDefImpl::BS_Error);
    if (image)
        image->Release();
    if (decoded)
        decoded->Release();
}

// === FROM GFxExporterInfoImpl.cpp ===

// FUNCTION: 0x009145A0
GFxMovieDefImpl *GFxLoaderImpl::CreateMovie_LoadState(GFxLoadStates *states,
                                                      const GFxURLBuilder::LocationInfo &location, UInt flags,
                                                      LoadStackItem *stack)
{
    GFxString url;
    states->BuildURL(&url, location);
    GFxResourceLib::BindHandle handle;
    GPtr<GFxMovieDataDef> data;
    GFxMovieDefImpl *movie = 0;
    GFxLog *log = states->GetLog();
    bool fresh = false;
    GPtr<GFxMovieBindProcess> bind;
    GPtr<GFxLoadProcess> process;
    GPtr<GFile> file;
    FileFormatType format = GFxLoader::File_Unopened;
    bool createBinding = (flags & GFxLoader::LoadThreadedBinding) || !(flags & GFxLoader::LoadOrdered);
    GFxImageCreator *creator = states->GetLoadTimeImageCreator(flags);
    GFxFileOpener *opener = states->GetFileOpener();
    SInt64 stamp = opener ? opener->GetFileModifyTime(url.ToCStr()) : 0;
    GFxResourceKey key =
        GFxMovieDataDef::CreateMovieFileKey(url.ToCStr(), stamp, opener, creator, states->GetPreprocessParams());
    GFxMovieDataDef::MovieDataType kind;
    if (states->GetLib()->BindResourceKey(&handle, key) == GFxResourceLib::RS_NeedsResolve)
    {
        file = *states->OpenFile(url.ToCStr(), flags);
        if (!file)
        {
            GFxString message = GFxString("GFxLoader failed to open \"") + url + "\"\n";
            handle.CancelResolve(message.ToCStr());
            return 0;
        }
        format = DetectFileFormat(file);
        switch (format)
        {
        case GFxLoader::File_SWF:
            if (flags & GFxLoader::LoadDisableSWF)
            {
                GFxString message = GFxString("Error loading SWF file \"") + url + "\" - GFX file format expected\n";
                if (log)
                    log->LogError(message.ToCStr());
                handle.CancelResolve(message.ToCStr());
                return 0;
            }
        case GFxLoader::File_GFX:
            kind = GFxMovieDataDef::MT_Flash;
            break;
        case GFxLoader::File_JPEG:
        case GFxLoader::File_PNG:
        case GFxLoader::File_TGA:
        case GFxLoader::File_DDS:
            if (flags & GFxLoader::LoadImageFiles)
            {
                kind = GFxMovieDataDef::MT_Image;
                break;
            }
        default: {
            GFxString message = GFxString("Unknown file format at URL \"") + url + "\"\n";
            if (log)
                log->LogError(message.ToCStr());
            handle.CancelResolve(message.ToCStr());
        }
            return 0;
        }
        data = *new GFxMovieDataDef(key, kind, url.ToCStr());
        if (data)
        {
            states->SetRelativePathForDataDef(data);
            if (kind == GFxMovieDataDef::MT_Flash)
            {
                process = *new GFxLoadProcess(data, states, flags);
                if (!process || !process->BeginSWFLoading(file))
                {
                    process = 0;
                    data = 0;
                }
            }
        }
        if (data)
        {
            if (kind != GFxMovieDataDef::MT_Flash || createBinding)
                movie = CreateMovieDefImpl(states, data, flags,
                                           kind == GFxMovieDataDef::MT_Flash ? &bind.GetRawRef() : 0, true, stack);
            handle.ResolveResource(data);
        }
        else
        {
            GFxString message = GFxString("Failed to load SWF file \"") + url + "\"\n";
            handle.CancelResolve(message.ToCStr());
            return 0;
        }
        fresh = true;
    }
    else
    {
        data = *static_cast<GFxMovieDataDef *>(handle.WaitForResolve());
        if (!data)
        {
            if (log)
                log->LogError("Error: %s", handle.GetResolveError());
            return 0;
        }
        kind = data->MovieType;
        states->SetRelativePathForDataDef(data);
    }
    if ((!fresh || !createBinding) && !movie)
        movie = CreateMovieDefImpl(states, data, flags, kind == GFxMovieDataDef::MT_Flash ? &bind.GetRawRef() : 0,
                                   false, stack);
    if (!movie)
        return 0;
    if (fresh)
    {
        if (kind == GFxMovieDataDef::MT_Flash)
        {
            GFxMovieBindProcess *bindDuringLoad =
                (flags & (GFxLoader::LoadThreadedBinding | GFxLoader::LoadOrdered)) ? 0 : bind.GetPtr();
            if (bindDuringLoad)
                process->SetBindProcess(bindDuringLoad);
            if ((flags & GFxLoader::LoadWaitCompletion) || !states->SubmitBackgroundTask(process))
                process->Execute();
            if (bindDuringLoad)
                bind = 0;
            process = 0;
            file = 0;
        }
        else
        {
            GPtr<GFxMovieImageLoadTask> task = *new GFxMovieImageLoadTask(data, movie, file, format, states);
            if ((flags & (GFxLoader::LoadWaitCompletion | GFxLoader::LoadOrdered)) ||
                !states->SubmitBackgroundTask(task))
            {
                task->Execute();
                if (!task->imageResource)
                {
                    if (movie)
                        movie->Release();
                    return 0;
                }
            }
        }
    }
    return BindMovieAndWait(movie, bind, states, flags, stack);
}

// FUNCTION: 0x00914E70
GFxImageResource *GFxLoaderImpl::LoadMovieImage(const char *filename, GFxImageLoader *loader, GFxLog *log)
{
    GImageInfoBase *image = loader ? loader->LoadImage(filename) : 0;
    if (!image)
    {
        if (log)
            log->LogScriptWarning("Could not load user image \"%s\" - GFxImageLoader failed "
                                  "or not specified\n",
                                  filename);
        image = CreateStaticUserImage();
    }
    GFxImageResource *result = image ? new GFxImageResource(image, GFxResource::Use_Bitmap) : 0;
    if (image)
        image->Release();
    return result;
}

// === FROM GFxSWFProcessInfo.cpp ===

// === GFxSharedStateImpl COMDATs ===
// FUNCTION: 0x00914EF0 std::ghashset_cached_entry::clear

// FUNCTION: 0x00914F10 std::ghash_set::add

// FUNCTION: 0x00915070
GFxMovieDef *GFxLoaderImpl::CreateMovie(const char *filename, UInt loadConstants)
{
    GPtr<GFxLoadStates> states = *new GFxLoadStates(this, 0, 0);
    if (loadConstants & GFxLoader::LoadOnThread)
        states->ThreadedLoading = true;
    if (!states->GetLib())
        return 0;
    GFxURLBuilder::LocationInfo location(GFxURLBuilder::File_Regular, filename);
    return CreateMovie_LoadState(states, location, loadConstants, 0);
}

// FUNCTION: 0x00915150 GFxMovieImageLoadTask::`scalar deleting destructor'

// FUNCTION: 0x009151B0 std::ghash_set::clear

// FUNCTION: 0x00915200 std::ghash_set::set_raw_capacity

// FUNCTION: 0x00915360 std::ghash_set::check_expand

// FUNCTION: 0x009153A0 GFxSharedStateImpl::GFxSharedStateImpl

// FUNCTION: 0x00915420 [thunk]:GFxSharedStateImpl::`vector deleting destructor'

// FUNCTION: 0x00915430 [thunk]:GFxSharedStateImpl::`vector deleting destructor'

// FUNCTION: 0x00915440 std::ghash_set::find_index_core

// FUNCTION: 0x009154A0 std::ghash_set::find_index_core

// FUNCTION: 0x00915500 std::ghash_set::remove_alt

// FUNCTION: 0x009155A0 std::ghash_set::set

// FUNCTION: 0x00915610 GFxSharedStateImpl::SetState

// FUNCTION: 0x00915680 GFxSharedStateImpl::GetStateAddRef

// FUNCTION: 0x00915710 GFxSharedStateImpl::GetStatesAddRef

// FUNCTION: 0x009157D0 GFxSharedStateImpl::~GFxSharedStateImpl

// From src/ThirdParty_Scaleform/0x00915840_FUN_00915840.cpp
// FUNCTION: 0x00915840
GFxLoaderImpl::GFxLoaderImpl(GFxResourceLib *pownerLib)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    if (pownerLib)
        pWeakResourceLib = pownerLib->GetWeakLib();
    pSharedState = *new GFxSharedStateImpl(0);

    if (pSharedState)
    {
        pSharedState->SetLog(GPtr<GFxLog>(*new GFxLog));
        pSharedState->SetImageCreator(GPtr<GFxImageCreator>(*new GFxImageCreator));
        pSharedState->SetFontPackParams(0);
        pSharedState->SetFontCacheManager(GPtr<GFxFontCacheManager>(*new GFxFontCacheManager(true)));
        pSharedState->SetTextClipboard(GPtr<GFxTextClipboard>(*new GFxTextClipboard));
        pSharedState->SetTextKeyMap(GPtr<GFxTextKeyMap>(*(new GFxTextKeyMap)->InitWindowsKeyMap()));
    }
}

// FUNCTION: 0x00511010 GFxLogBase<GFxLog>::`scalar deleting destructor'
