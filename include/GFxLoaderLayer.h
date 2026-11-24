#pragma once
#define DAO_GFX_LAYER_ACTIVE
// The Scaleform loader layer as root headers, settled from the exe (SR3, SR4). Together they replace the SDK's
// gfx/GFxLoader.h (25 classes) and gfx/GFxLog.h for game code: every one of them includes this header at its end, and
// this header sets the SDK's include guards at its end, so the gfx headers above the loader (gfx/GFxPlayer.h,
// gfx/GFxObject.h, gfx/GFxAction.h ...) take the classes from here. Nothing in include/gfx is edited.
#include "GFxLoaderForward.h"
#include "GFxState.h"
#include "GFxLogBase.h"
#include "GFxSharedState.h"  // includes the state classes
#include "GFxLog.h"
#include "GFxMovieInfo.h"
#include "GFxExporterInfo.h"
#include "GFxWWHelper.h"
#include "GFxJpegSupport.h"
#include "GFxZlibSupport.h"
#include "GFxLoader.h"

// The SDK declares these in GFxSharedState and defines them beside the state (GFxLog.h) or in the game only.
inline void GFxSharedState::SetLog(GFxLog *logArg)
{
    SetState(GFxState::State_Log, logArg);
}
inline GPtr<GFxLog> GFxSharedState::GetLog() const
{
    return *(GFxLog*)GetStateAddRef(GFxState::State_Log);
}
inline void GFxSharedState::SetZlibSupport(GFxZlibSupportBase* pzlib) { SetState(GFxState::State_ZlibSupport, pzlib); }
inline void GFxSharedState::SetJpegSupport(GFxJpegSupport* pjpeg) { SetState(GFxState::State_JpegSupport, pjpeg); }

#ifndef INC_GFXLOG_H
#define INC_GFXLOG_H
#endif
#ifndef INC_GFXLOADER_H
#define INC_GFXLOADER_H
#endif
