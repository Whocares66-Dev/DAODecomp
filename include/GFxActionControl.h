#pragma once
#define DAO_GFX_LAYER_DEFER  // GFxState.h must not complete the layer before this class is defined
// GFxActionControl: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"

class GFxActionControl : public GFxState
{
    protected:
    UInt ActionFlags;

    public:

    enum ActionControlFlags
    {
        Action_Verbose = 0x01,
        Action_ErrorSuppress = 0x02,
        Action_LogRootFilenames = 0x04,
        Action_LogChildFilenames = 0x08,
        Action_LogAllFilenames = 0x04 | 0x08,
        Action_LongFilenames = 0x10,
    };

    GFxActionControl(UInt actionFlagsArg = Action_LogChildFilenames)
    : GFxState(State_ActionControl), ActionFlags(actionFlagsArg)
    { }

    inline void SetActionFlags(UInt actionFlagsArg) { ActionFlags = actionFlagsArg; }
    inline UInt GetActionFlags() const { return ActionFlags; }

    inline void SetVerboseAction(bool verboseActionArg)
    {
        ActionFlags = (ActionFlags & ~(Action_Verbose)) | (verboseActionArg ? Action_Verbose : 0);
    }

    inline void SetActionErrorSuppress(bool suppressErrorsArg)
    {
        ActionFlags = (ActionFlags & ~(Action_ErrorSuppress)) | (suppressErrorsArg ? Action_ErrorSuppress : 0);
    }

    inline void SetLogRootFilenames(bool logRootFilenamesArg)
    {
        ActionFlags = (ActionFlags & ~(Action_LogRootFilenames)) | (logRootFilenamesArg ? Action_LogRootFilenames : 0);
    }

    inline void SetLogChildFilenames(bool logChildFilenamesArg)
    {
        ActionFlags = (ActionFlags & ~(Action_LogChildFilenames)) | (logChildFilenamesArg ? Action_LogChildFilenames : 0);
    }

    inline void SetLogAllFilenames(bool logAllFilenamesArg)
    {
        ActionFlags = (ActionFlags & ~(Action_LogAllFilenames)) | (logAllFilenamesArg ? Action_LogAllFilenames : 0);
    }

    inline void SetLongFilenames(bool longFilenamesArg)
    {
        ActionFlags = (ActionFlags & ~(Action_LongFilenames)) | (longFilenamesArg ? Action_LongFilenames : 0);
    }

};

// The loader layer is one unit for game code: any of its headers completes the others (GFxLoaderLayer.h).
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#endif
