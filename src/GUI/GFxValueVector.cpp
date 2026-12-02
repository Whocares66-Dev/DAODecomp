#include "GuiMovie.h"
#include "GUI/ScaleformTokenObserver.h"
#include "GUI/GUISystem.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/ScaleformRenderer.h"
#include "Renderer/GTextureD3D9Impl.h"
#include "TexManager/TextureManager.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include "gfx/GFxPlayer.h"
#include "gfx/GFxEvent.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GImageInfo.h"
#include "GFxMovieView.h"

// The standard-library members GuiMovie.cpp calls out of line (declared there without a body).

// FUNCTION: 0x00519A20 std::vector<GFxValue>::resize
template __declspec(noinline) void std::vector<GFxValue>::resize(std::vector<GFxValue>::size_type);
