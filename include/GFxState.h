#ifndef DAO_ROOT_GFXSTATE_H
#define DAO_ROOT_GFXSTATE_H

#include "gfx/GTypes.h"
#include "gfx/GRefCount.h"

class GFxState : public GRefCountBase<GFxState>
{
  public:
    enum StateType
    {
        State_None,

        State_RenderConfig,
        State_RenderStats,
        State_Translator,
        State_Log,
        State_ImageLoader,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,

        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,

        State_FontPackParams,
        State_FontCacheManager,
        State_FontLib,
        State_FontProvider,
        State_FontMap,
        State_GradientParams,
        State_TaskManager,
        State_TextClipboard,
        State_TextKeyMap,
        State_PreprocessParams,
        State_IMEManager,
        State_Extension = 0x1B,

        // The game's list is longer than the SDK copy's: the jpeg and zlib support
        // states (GFxJpegSupportBase, GFxZlibSupportBase constructors pass 0x1C and
        // 0x1D).
        State_JpegSupport = 0x1C,
        State_ZlibSupport = 0x1D,
        State_FontCompactorParams = 0x1E, // Eighth query in GFxMovieDefBindStates at 0x0091DAE0.
        State_PNGSupport = 0x1F,          // GFxLoadStates requests this at 0x0091F4BE.
        State_TestStream = 0x20
    };

  protected:
    StateType SType;

  public:
    GFxState(StateType stArg = State_None) : SType(stArg)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    }
    virtual ~GFxState()
    {
    }

    inline StateType GetStateType() const
    {
        return SType;
    }
};

#endif
