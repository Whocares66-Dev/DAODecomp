// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFile.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxText.h"
#include "gfx/GFxFontGlyphPacker.h"
#include "gfx/GFxFontManager.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"

#define GFX_FONTLIB_IMPORT_KEY "gfxfontlib.swf"

// FUNCTION: 0x00917B60
GFxMovieBindProcess::GFxMovieBindProcess(GFxLoadStates *lsArg, GFxMovieDefImpl *defImplArg,
                                         GFxLoaderImpl::LoadStackItem *loadStackArg)
    : GFxLoaderTask(lsArg, Id_MovieBind), pFrameBindData(0), GlyphTextureIdGen(GFxResourceId::IdType_DynFontImage),
      pBindData(defImplArg->pBindData), pLoadStack(loadStackArg)
{

    pDataDef = pBindData->GetDataDef();
    Stripped = ((pDataDef->GetSWFFlags() & GFxMovieInfo::SWF_Stripped) != 0);
}

// FUNCTION: 0x00917BD0 GFxMovieBindProcess::OnAbandon

// FUNCTION: 0x00917C00
GFxMovieBindProcess::~GFxMovieBindProcess()
{
    if (pBindData)
    {
        if (pBindData->GetBindState() == GFxMovieDefImpl::BS_InProgress)
            pBindData->SetBindState(GFxMovieDefImpl::BS_Canceled);
        pBindData = 0;
    }
}

// FUNCTION: 0x00917C60
void GFxMovieBindProcess::FinishBinding()
{
    pBindData->ResourceBinding.Freeze();
}

// FUNCTION: 0x0091C8D0
GFxMovieBindProcess::BindStateType GFxMovieBindProcess::BindNextFrame()
{
    if (!pBindData)
        return GFxMovieDefImpl::BS_Canceled;

    BindStateType startBindStateTypeVar = GetBindStateType();

    if (startBindStateTypeVar != GFxMovieDefImpl::BS_InProgress)
    {
        if (startBindStateTypeVar == GFxMovieDefImpl::BS_NotStarted)
        {
            SetBindState(GFxMovieDefImpl::BS_InProgress | GetBindStateFlags());
            GASSERT(pBindData->BindingFrame == 0);
        }
        else
        {
            return startBindStateTypeVar;
        }
    }

    GFxFrameBindData *frameDataVar = GetNextFrameBindData();

#ifndef GFC_NO_THREADSUPPORT
    if (!frameDataVar)
    {
        GFxMovieDataDef::LoadTaskData *loadDataVar = pDataDef->pData;

        GMutex::Locker lockVar(&loadDataVar->FrameUpdateMutex);
        frameDataVar = GetNextFrameBindData();

        while ((frameDataVar == 0) && (loadDataVar->LoadState == GFxMovieDataDef::LS_LoadingFrames) &&
               !pBindData->BindingCanceled)
        {
            loadDataVar->FrameUpdated.Wait(&loadDataVar->FrameUpdateMutex);
            frameDataVar = GetNextFrameBindData();
        }

        if (loadDataVar->LoadState == GFxMovieDataDef::LS_LoadCanceled)
            pBindData->BindingCanceled = true;
    }
#endif

    if (!frameDataVar || pBindData->BindingCanceled)
    {
        FinishBinding();
        BindStateType bindStateVar =
            pBindData->BindingCanceled ? GFxMovieDefImpl::BS_Canceled : GFxMovieDefImpl::BS_Error;
        SetBindState(bindStateVar | GetBindStateFlags());

        pBindData = 0;
        return bindStateVar;
    }

    GASSERT(pBindData->BindingFrame == frameDataVar->Frame);
    pFrameBindData = frameDataVar;

    GFxLoadStates *lsVar = pLoadStates;
    UInt loadFlagsVar = pBindData->LoadFlags;

    if (!(loadFlagsVar & GFxLoader::LoadDisableImports))
    {
        UInt iimportVar;
        GFxImportData *importDataVar = frameDataVar->pImportData;

        for (iimportVar = 0; iimportVar < frameDataVar->ImportCount; iimportVar++, importDataVar = importDataVar->pNext)
        {
            GASSERT(importDataVar != 0);
            GASSERT(importDataVar->Frame <= pBindData->BindingFrame);

            const GFxString &sourceURLVar = importDataVar->SourceUrl;

            static const char fontlibKey[] = GFX_FONTLIB_IMPORT_KEY;
            const UPInt fontlibKeySizeVar = sizeof(fontlibKey) - 1;

            if ((sourceURLVar.GetSize() >= fontlibKeySizeVar) &&
                (GFxString::CompareNoCase(sourceURLVar.ToCStr() + (sourceURLVar.GetSize() - fontlibKeySizeVar),
                                          fontlibKey) == 0))
            {
                GPtr<GFxMovieDefImpl> defImplVar = *pBindData->GetMovieDefImplAddRef();
                if (!defImplVar)
                    continue;
                GPtr<GFxFontLib> fontLibVar = defImplVar->GetFontLib();
                if (fontLibVar)
                {
                    pBindData->ResolveImportThroughFontLib(importDataVar);
                    continue;
                }
            }

            GFxMovieDefImpl *defVar = 0;

            GPtr<GFxLoadStates> importLoadStatesVar = *lsVar->CloneForImport();

            UInt importLoadFlagsVar = loadFlagsVar | GFxLoader::LoadWaitCompletion;

            GFxLoaderImpl::LoadStackItem loadStackVar(pBindData->pDefImpl_Unsafe);
            if (!pLoadStack)
                pLoadStack = &loadStackVar;
            else
            {
                GFxLoaderImpl::LoadStackItem *tailVar = pLoadStack;
                while (tailVar->pNext)
                    tailVar = tailVar->pNext;
                tailVar->pNext = &loadStackVar;
            }

            if (Stripped && (sourceURLVar.GetSize() > 4) &&
                (GFxString::CompareNoCase(sourceURLVar.ToCStr() + (sourceURLVar.GetSize() - 4), ".swf") == 0))
            {
                GFxURLBuilder::LocationInfo locVar(GFxURLBuilder::File_Import, sourceURLVar, lsVar->GetRelativePath());
                locVar.FileName.Resize(sourceURLVar.GetSize() - 4);
                locVar.FileName += ".gfx";

                defVar =
                    GFxLoaderImpl::CreateMovie_LoadState(importLoadStatesVar, locVar, importLoadFlagsVar, pLoadStack);
            }

            if (!defVar)
            {
                GFxURLBuilder::LocationInfo locVar(GFxURLBuilder::File_Import, sourceURLVar, lsVar->GetRelativePath());
                defVar =
                    GFxLoaderImpl::CreateMovie_LoadState(importLoadStatesVar, locVar, importLoadFlagsVar, pLoadStack);
            }

            if (pLoadStack == &loadStackVar)
                pLoadStack = NULL;
            else
            {
                GFxLoaderImpl::LoadStackItem *tailVar = pLoadStack;
                while (tailVar->pNext)
                {
                    if (tailVar->pNext == &loadStackVar)
                    {
                        tailVar->pNext = tailVar->pNext->pNext;
                        break;
                    }
                    tailVar = tailVar->pNext;
                }
                GASSERT(!tailVar->pNext);
            }

            if (!defVar)
            {
                FinishBinding();
                SetBindState(GFxMovieDefImpl::BS_Error | GetBindStateFlags());
                return GFxMovieDefImpl::BS_Error;
            }
            else
            {
                bool recursiveVar = (defVar->pBindData == pBindData);
                if (recursiveVar && lsVar->GetLog())
                    lsVar->GetLog()->LogWarning("Warning: Self recursive import detected in '%s'\n",
                                                sourceURLVar.ToCStr());

                pBindData->ResolveImport(importDataVar, defVar, lsVar, recursiveVar);

                GFxImportVisitor *importVistorVar = lsVar->GetBindStates()->pImportVisitor;
                if (importVistorVar)
                {
                    GPtr<GFxMovieDefImpl> defImplVar = *pBindData->GetMovieDefImplAddRef();
                    if (defImplVar)
                        importVistorVar->Visit(defImplVar, defVar, sourceURLVar.ToCStr());
                }

                defVar->Release();
            }
        }
    }

    GFxResourceDataNode *resDataVar = frameDataVar->pResourceData;
    UInt iresVar;
    GFxResourceBinding &resourceBindingVar = pBindData->ResourceBinding;

    for (iresVar = 0; iresVar < frameDataVar->ResourceCount; iresVar++, resDataVar = resDataVar->pNext)
    {
        GASSERT(resDataVar != 0);

        if (!resDataVar->Data.IsValid())
        {
        }
        else
        {
            GFxResourceBindData bdVar;
            bdVar.pBinding = &resourceBindingVar;
            bdVar.pResource = 0;

            if (resDataVar->Data.CreateResource(&bdVar, lsVar))
            {
                resourceBindingVar.SetBindData(resDataVar->BindIndex, bdVar);
            }
            else
            {
                if (pBindData->BindingCanceled)
                {
                    FinishBinding();
                    SetBindState(GFxMovieDefImpl::BS_Canceled | GetBindStateFlags());
                    pBindData = 0;
                    return GFxMovieDefImpl::BS_Canceled;
                }

                resourceBindingVar.SetBindData(resDataVar->BindIndex, bdVar);
            }
        }
    }

    if (frameDataVar->FontCount)
    {
        GTL::garray<GFxFontResource *> fontsVar;

        GFxFontDataUseNode *fontDataVar = frameDataVar->pFontData;
        UInt ifontVar;

        for (ifontVar = 0; ifontVar < frameDataVar->FontCount; ifontVar++, fontDataVar = fontDataVar->pNext)
        {
            GASSERT(fontDataVar != 0);

            GFxResourceBindData rbdVar;
            resourceBindingVar.GetResourceData(&rbdVar, fontDataVar->BindIndex);

            if (rbdVar.pResource)
            {
                GASSERT(rbdVar.pResource->GetResourceType() == GFxResource::RT_Font);
                GFxFontResource *fontVar = (GFxFontResource *)rbdVar.pResource.GetPtr();
                fontsVar.push_back(fontVar);
            }
        }

        if (fontsVar.size())
        {
            if (lsVar->GetFontPackParams() != 0)
            {
                GFx_GenerateFontBitmaps(lsVar->GetFontPackParams(), fontsVar, lsVar->GetBindStates()->pImageCreator,
                                        lsVar->GetRenderConfig(), lsVar->pLog, &GlyphTextureIdGen,
                                        lsVar->IsThreadedLoading());
            }
        }
    }

    pBindData->BytesLoaded = frameDataVar->BytesLoaded;
    GAtomicOps<UInt>::Store_Release(&pBindData->BindingFrame, pBindData->BindingFrame + 1);

    if (pBindData->BindingFrame == 1)
    {
        SetBindState(GetBindState() | GFxMovieDefImpl::BSF_Frame1Loaded);
    }

    if (pBindData->BindingFrame == pDataDef->GetFrameCount())
    {
        pBindData->BytesLoaded = pDataDef->GetFileBytes();
        FinishBinding();

        SetBindState(GFxMovieDefImpl::BS_Finished | GetBindStateFlags() | GFxMovieDefImpl::BSF_LastFrameLoaded);
    }

    GFxProgressHandler *phVar = lsVar->GetProgressHandler();
    if (phVar)
    {
        phVar->ProgressUpdate(GFxProgressHandler::Info(pBindData->GetDataDef()->pData->FileURL, pBindData->BytesLoaded,
                                                       pBindData->GetDataDef()->GetFileBytes(), pBindData->BindingFrame,
                                                       pBindData->GetDataDef()->GetFrameCount()));
    }

    return GetBindStateType();
}

// FUNCTION: 0x0091D2B0 GFxMovieBindProcess::Execute
