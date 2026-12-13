#pragma once
// GFxSharedState as the game has it (SL, 2026-11-24; SR4). RTTI:
// GFxSharedState, with GFxFileConstants at +4 (after the vptr). Its own vftable
// 0x00B47F50 has 5 slots:
//   0 GetSharedImpl    0x004137B0 (returns 0)
//   1 ~GFxSharedState  0x0090C320 (scalar deleting destructor)
//   2 SetState         0x0090C2C0
//   3 GetStateAddRef   0x0090C2E0
//   4 GetStatesAddRef  0x0090C300
// GFxLoader's vftable 0x00B47F68 repeats slots 2-4 and adds CheckTagLoader
// 0x0090C440 (6 slots). The three state functions are out of line in the game
// (the SDK's are inline); the typed getters and setters are the SDK's, with the
// game's two extra states (zlib 0x1D, jpeg 0x1C). The inline definitions of
// those SDK declares elsewhere (SetLog, SetRenderConfig, SetIMEManager ...)
// live in the headers of their states, as in the SDK.
#include "GFxLoaderForward.h"
#include "GFxState.h"
#include "GFxResource.h"
#include "GFxTranslator.h"
#include "GFxImageLoader.h"
#include "GFxActionControl.h"
#include "GFxUserEventHandler.h"
#include "GFxFSCommandHandler.h"
#include "GFxFileOpener.h"
#include "GFxURLBuilder.h"
#include "GFxImageCreator.h"
#include "GFxParseControl.h"
#include "GFxProgressHandler.h"
#include "GFxFontPackParams.h"
#include "GFxFontCacheManager.h"
#include "GFxFontProvider.h"
#include "GFxFontMap.h"
#include "GFxGradientParams.h"
#include "GFxPreprocessParams.h"
#include "GFxTextClipboard.h"
#include "GFxTextKeyMap.h"
#include "GFxLog.h"
#include "GFxZlibSupport.h"
#include "GFxJpegSupport.h"
#include "GFxPNGSupport.h"

class GFxExtensionState;

class GFxSharedState : public GFxFileConstants
{
  protected:
    virtual GFxSharedState *GetSharedImpl() const
    {
        return 0;
    }

  public:
    virtual ~GFxSharedState()
    {
    }

    virtual void SetState(GFxState::StateType stateArg, GFxState *statePtrArg);

    virtual GFxState *GetStateAddRef(GFxState::StateType stateArg) const;

    virtual void GetStatesAddRef(GFxState **stateListArg, const GFxState::StateType *statesArg, UInt countArg) const;

    inline GFxExtensionState *GetExtensionStateAddRef() const;

    inline void SetRenderConfig(GFxRenderConfig *pri);
    inline GPtr<GFxRenderConfig> GetRenderConfig() const;

    inline void SetRenderConfig(GRenderer *prenderer, Float maxError = 1.0f, UInt rendererFlags = 0);
    inline GPtr<GRenderer> GetRenderer() const;

    inline void SetRenderStats(GFxRenderStats *prs);
    inline GPtr<GFxRenderStats> GetRenderStats() const;

    inline void SetLog(GFxLog *plog);
    inline GPtr<GFxLog> GetLog() const;

    inline void SetTranslator(GFxTranslator *trArg)
    {
        SetState(GFxState::State_Translator, trArg);
    }
    inline GPtr<GFxTranslator> GetTranslator() const
    {
        return GetTypedState<GFxTranslator>(GFxState::State_Translator);
    }

    inline void SetImageLoader(GFxImageLoader *milArg)
    {
        SetState(GFxState::State_ImageLoader, milArg);
    }
    inline GPtr<GFxImageLoader> GetImageLoader() const
    {
        return GetTypedState<GFxImageLoader>(GFxState::State_ImageLoader);
    }

    inline GImageInfoBase *LoadMovieImage(const char *urlArg)
    {
        GFxImageLoader *pVar = GetImageLoader();
        return pVar ? pVar->LoadImage(urlArg) : 0;
    }

    inline void SetActionControl(GFxActionControl *acArg)
    {
        SetState(GFxState::State_ActionControl, acArg);
    }
    inline GPtr<GFxActionControl> GetActionControl() const
    {
        return GetTypedState<GFxActionControl>(GFxState::State_ActionControl);
    }

    inline void SetUserEventHandler(GFxUserEventHandler *riArg)
    {
        SetState(GFxState::State_UserEventHandler, riArg);
    }
    inline GPtr<GFxUserEventHandler> GetUserEventHandler() const
    {
        return GetTypedState<GFxUserEventHandler>(GFxState::State_UserEventHandler);
    }

    inline void SetFSCommandHandler(GFxFSCommandHandler *psArg)
    {
        SetState(GFxState::State_FSCommandHandler, psArg);
    }
    inline GPtr<GFxFSCommandHandler> GetFSCommandHandler() const
    {
        return GetTypedState<GFxFSCommandHandler>(GFxState::State_FSCommandHandler);
    }

    inline void SetExternalInterface(GFxExternalInterface *p);
    inline GPtr<GFxExternalInterface> GetExternalInterface() const;

    inline void SetFileOpener(GFxFileOpener *trArg)
    {
        SetState(GFxState::State_FileOpener, trArg);
    }
    inline GPtr<GFxFileOpener> GetFileOpener() const
    {
        return GetTypedState<GFxFileOpener>(GFxState::State_FileOpener);
    }

    GFile *OpenFileEx(const char *pfilename, class GFxLog *plog);

    GFile *OpenFile(const char *pfilename);

    inline void SetURLBuilder(GFxURLBuilder *trArg)
    {
        SetState(GFxState::State_URLBuilder, trArg);
    }
    inline GPtr<GFxURLBuilder> GetURLBuilder() const
    {
        return GetTypedState<GFxURLBuilder>(GFxState::State_URLBuilder);
    }

    inline void SetImageCreator(GFxImageCreator *trArg)
    {
        SetState(GFxState::State_ImageCreator, trArg);
    }
    inline GPtr<GFxImageCreator> GetImageCreator() const
    {
        return GetTypedState<GFxImageCreator>(GFxState::State_ImageCreator);
    }

    GImageInfoBase *CreateImageInfo(const GFxImageCreateInfo &info);

    inline void SetParseControl(GFxParseControl *trArg)
    {
        SetState(GFxState::State_ParseControl, trArg);
    }
    inline GPtr<GFxParseControl> GetParseControl() const
    {
        return GetTypedState<GFxParseControl>(GFxState::State_ParseControl);
    }

    inline void SetProgressHandler(GFxProgressHandler *trArg)
    {
        SetState(GFxState::State_ProgressHandler, trArg);
    }
    inline GPtr<GFxProgressHandler> GetProgressHandler() const
    {
        return GetTypedState<GFxProgressHandler>(GFxState::State_ProgressHandler);
    }

    inline void SetImportVisitor(GFxImportVisitor *ptr);
    inline GPtr<GFxImportVisitor> GetImportVisitor() const;

    inline void SetFontPackParams(GFxFontPackParams *trArg)
    {
        SetState(GFxState::State_FontPackParams, trArg);
    }
    inline GPtr<GFxFontPackParams> GetFontPackParams() const
    {
        return GetTypedState<GFxFontPackParams>(GFxState::State_FontPackParams);
    }

    inline void SetFontCacheManager(GFxFontCacheManager *trArg)
    {
        SetState(GFxState::State_FontCacheManager, trArg);
    }
    inline GPtr<GFxFontCacheManager> GetFontCacheManager() const
    {
        return GetTypedState<GFxFontCacheManager>(GFxState::State_FontCacheManager);
    }

    inline void SetFontLib(GFxFontLib *pfl);
    inline GPtr<GFxFontLib> GetFontLib() const;

    inline void SetFontProvider(GFxFontProvider *trArg)
    {
        SetState(GFxState::State_FontProvider, trArg);
    }
    inline GPtr<GFxFontProvider> GetFontProvider() const
    {
        return GetTypedState<GFxFontProvider>(GFxState::State_FontProvider);
    }

    inline void SetFontMap(GFxFontMap *trArg)
    {
        SetState(GFxState::State_FontMap, trArg);
    }
    inline GPtr<GFxFontMap> GetFontMap() const
    {
        return GetTypedState<GFxFontMap>(GFxState::State_FontMap);
    }

    inline void SetGradientParams(GFxGradientParams *trArg)
    {
        SetState(GFxState::State_GradientParams, trArg);
    }
    inline GPtr<GFxGradientParams> GetGradientParams() const
    {
        return GetTypedState<GFxGradientParams>(GFxState::State_GradientParams);
    }

    inline void SetPreprocessParams(GFxPreprocessParams *trArg)
    {
        SetState(GFxState::State_PreprocessParams, trArg);
    }
    inline GPtr<GFxPreprocessParams> GetPreprocessParams() const
    {
        return GetTypedState<GFxPreprocessParams>(GFxState::State_PreprocessParams);
    }

    inline void SetTaskManager(GFxTaskManager *ptr);
    inline GPtr<GFxTaskManager> GetTaskManager() const;

    inline void SetTextClipboard(GFxTextClipboard *trArg)
    {
        SetState(GFxState::State_TextClipboard, trArg);
    }
    inline GPtr<GFxTextClipboard> GetTextClipboard() const
    {
        return GetTypedState<GFxTextClipboard>(GFxState::State_TextClipboard);
    }

    inline void SetTextKeyMap(GFxTextKeyMap *trArg)
    {
        SetState(GFxState::State_TextKeyMap, trArg);
    }
    inline GPtr<GFxTextKeyMap> GetTextKeyMap() const
    {
        return GetTypedState<GFxTextKeyMap>(GFxState::State_TextKeyMap);
    }

    inline void SetZlibSupport(class GFxZlibSupportBase *pzlib);
    inline void SetJpegSupport(class GFxJpegSupport *pjpeg);

    inline GPtr<GFxJpegSupport> GetJpegSupport() const
    {
        return GetTypedState<GFxJpegSupport>(GFxState::State_JpegSupport);
    }
    inline GPtr<GFxZlibSupport> GetZlibSupport() const
    {
        return GetTypedState<GFxZlibSupport>(GFxState::State_ZlibSupport);
    }
    inline GPtr<GFxPNGSupport> GetPNGSupport() const
    {
        return GetTypedState<GFxPNGSupport>(GFxState::State_PNGSupport);
    }

    inline void SetIMEManager(GFxIMEManager *ptr);
    inline GPtr<GFxIMEManager> GetIMEManager() const;

  private:
    template <class T> GPtr<T> GetTypedState(GFxState::StateType type) const
    {
        // GetStateAddRef transfers one reference when the state is present.
        return GPtr<T>(static_cast<T *>(GetStateAddRef(type)), GPtr<T>::Adopt);
    }
};

inline void GFxSharedState::SetLog(GFxLog *logArg)
{
    SetState(GFxState::State_Log, logArg);
}
inline GPtr<GFxLog> GFxSharedState::GetLog() const
{
    return GetTypedState<GFxLog>(GFxState::State_Log);
}
inline void GFxSharedState::SetZlibSupport(GFxZlibSupportBase *pzlib)
{
    SetState(GFxState::State_ZlibSupport, pzlib);
}
inline void GFxSharedState::SetJpegSupport(GFxJpegSupport *pjpeg)
{
    SetState(GFxState::State_JpegSupport, pjpeg);
}
