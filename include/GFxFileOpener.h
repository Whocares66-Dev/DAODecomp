#pragma once
// GFxFileOpener as the game has it: the SDK's class (OpenFile, GetFileModifyTime, OpenFileEx, which is virtual here: slot 3), with one more base,
// GFxFileOpenerBase, between it and GFxState (RTTI). The game's default OpenFile opens a GSysFile (mode 0x21 =
// read | buffered, permissions 0x1b6); EclipseGFxFileOpener overrides OpenFile.
#include "gfx/GRefCount.h"
#include "GFxState.h"
#include "GFile.h"
#include "GSysFile.h"
#include "GFxSharedState.h"

class GFxLog;

// Abstract in the game: no vftable store in its constructor, which also clears the global 0x00C3FAE8. The SDK's
// GFxFileOpener constructor does that (GFx_Compile_with_GFC_BUILD_DEBUG = 0), so the global has the SDK's name.
extern "C" int GFx_Compile_with_GFC_BUILD_DEBUG;
class __declspec(novtable) GFxFileOpenerBase : public GFxState {
public:
    GFxFileOpenerBase() : GFxState(State_FileOpener) { GFx_Compile_with_GFC_BUILD_DEBUG = 0; }
};

class GFxFileOpener : public GFxFileOpenerBase {
public:
    virtual GFile* OpenFile(const char* purl);
    virtual __int64 GetFileModifyTime(const char* purl);
    virtual GFile* OpenFileEx(const char* purl, GFxLog* plog);
};

inline void GFxSharedState::SetFileOpener(GFxFileOpener* popener) { SetState(GFxState::State_FileOpener, popener); }
