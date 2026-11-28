// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxImageResource.h"
void FUN_00913CB0(const GFxLogBase<GFxLog> *, const char *, ...);
#include "GFxLoader.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxLoadProcess.h"
#include <new>

#include <string.h>
#include "gfx/GFile.h"

#include "gfx/GImage.h"
#include "gfx/GImageInfo.h"

#include "gfx/GFunctions.h"

// GFxLoaderImpl's destructor on the SDK's class (gfx/GFxLoaderImpl.h). The
// game's destructor body is a separate function, 0x009135F0 (it abandons the
// pending load tasks: it gets the task manager, state 0x16, and walks the load
// process list under the lock). The SDK header has no such member, so it is
// called as the unnamed function it is and is not decompiled yet.

extern "C" int GFx_Compile_with_GFC_BUILD_DEBUG = 0;

void __fastcall FUN_009135F0(GFxLoaderImpl *loader);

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
        const char *pattern = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaarr#"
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

// FUNCTION: 0x00914340
GFxLoaderImpl::~GFxLoaderImpl()
{
    FUN_009135F0(this);
}

// FUNCTION: 0x009143A0 [thunk]:GFxLoaderImpl::`vector deleting destructor'
// FUNCTION: 0x009143B0 [thunk]:GFxLoaderImpl::`vector deleting destructor'

// FUNCTION: 0x009143C0 GFxLoaderImpl::GetSharedImpl

// FUNCTION: 0x00914E70
GFxImageResource *GFxLoaderImpl::LoadMovieImage(const char *filename, GFxImageLoader *loader, GFxLog *log)
{
    GImageInfoBase *image = loader ? loader->LoadImage(filename) : 0;
    if (!image)
    {
        if (log)
            FUN_00913CB0(log,
                         "Could not load user image \"%s\" - GFxImageLoader failed "
                         "or not specified\n",
                         filename);
        image = CreateStaticUserImage();
    }
    GFxImageResource *result = image ? new GFxImageResource(image, GFxResource::Use_Bitmap) : 0;
    if (image)
        image->Release();
    return result;
}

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
